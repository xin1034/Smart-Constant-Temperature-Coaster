#include "stm32f10x.h"               // Device header
#include "Delay.h"
#include "Buzzer.h"
#include "OLED.h"
#include "key.h"
#include "DS18B20.h"
#include "PID.h"
#include "heater_pwm.h"
#include <stdio.h> 

int current_temp = 25;      // 当前温度（25℃）
int target_temp = 50;       // 目标温度（50℃） 可以按键调节
int timer_hours = 1;        // 定时小时
int volume = 50;            // 音量
int heater_power = 0;        // 当前加热功率

int countdown_seconds = 0;//倒计时还剩多少秒
int countdown_enable = 0;//倒计时是否开启（1=开，0=关）
int reminder_flag = 0;//时间到了，提醒标志（1=响）

PID_TypeDef pid;

//倒计时函数
void SetCountdown(int hours)
{
	countdown_seconds =hours *3600;
	countdown_enable =1;
	reminder_flag =0;
}

//每秒更新倒计时，时间到了就响蜂鸣器！
void UpdateCountdown(void)
{
    if(countdown_enable && countdown_seconds > 0) //如果：倒计时开启 + 时间还没到 0
    {
        countdown_seconds--;//秒数 -1
        if(countdown_seconds == 0 && reminder_flag == 0)//当时间刚刚变成 0，而且还没提醒过→ 进入提醒
        {
            reminder_flag = 1;
            Buzzer_Reminder();//调用蜂鸣器提醒！
        }
    }
}

//获取剩余时间（时：分）
void GetRemainingTime(int *hours, int *minutes)
{
    *hours = countdown_seconds / 3600;
    *minutes = (countdown_seconds % 3600) / 60;
}

//按键处理
void HandleKeyPress(uint8_t key) //处理按键按下
{
    if(key == KEY_UP)//如果按的是温度+
    {
        target_temp += 10;//温度+10
        if(target_temp > 100) target_temp = 100;
        PID_SetTarget(&pid, target_temp);//告诉pid目标温度
        Buzzer_Beep(50);//蜂鸣器响一声表示按键生效
    }
	if(key == KEY_DOWN)
    {
        target_temp -= 10;
        if(target_temp < 0) target_temp = 0;
        PID_SetTarget(&pid, target_temp);
        Buzzer_Beep(50);
    }
	//按 SET 键 → 切换定时时间档位
	if(key == KEY_SET)
    {
        timer_hours++;
        if(timer_hours > 5) timer_hours = 1;
        SetCountdown(timer_hours); // 重置倒计时为新挡位
        Buzzer_Beep(50);
    }
	//调节音量
	if(key == KEY_VOL_UP)
    {
        volume += 10;
        if(volume > 100) volume = 100;
        Buzzer_SetVolume(volume);
        Buzzer_Beep(50);
    }
    
    if(key == KEY_VOL_DOWN)
    {
        volume -= 10;
        if(volume < 0) volume = 0;
        Buzzer_SetVolume(volume);
        Buzzer_Beep(50);
    }
}

//显示界面 
void ShowMainScreen(void)
{
    char buf[20];//存放字符串缓冲区
	int hours, minutes; 
	GetRemainingTime(&hours, &minutes);//获取倒计时还剩多久

    // 第1行：当前水温
    sprintf(buf, "Curr:%dC",current_temp);
    OLED_ShowString(1, 1, buf);
    // 第2行：目标温度
    sprintf(buf, "Targ:%dC",target_temp);
    OLED_ShowString(2, 1, buf);
    // 第3行：定时（显示剩余时间/设定时间，格式：小时:分钟）
    if(countdown_enable && countdown_seconds > 0)//如果在倒计时，就会显示倒计剩余时间和设定的时间
    {
        sprintf(buf, "Timer:%dH%02dM/%dH", hours, minutes, timer_hours);
    }
    else if(countdown_seconds == 0 && reminder_flag == 1)//时间到 → 显示提醒
    {
        sprintf(buf, "Timer:Time's up!");//显示 时间到！
    }
    else
    {
        sprintf(buf, "Timer:--:--");// 没开启定时 → 显示横线
    }
    OLED_ShowString(3, 1, buf);

//第4行：音量 + 进度条
	sprintf(buf, "Vol:%3d%%",  volume);
    OLED_ShowString(4, 1, buf);
    OLED_ShowProgressBar(4, 9, 10, volume);
}

//实现"非阻塞延时"，让程序既能定时执行任务，又能随时响应按键。
int main(void)
{
	uint8_t key;//存储按键值1-5
    uint32_t last_tick = 0;//上一次读按键的时间
    uint32_t current_tick;//当前的时间点
    // 1. 初始化所有模块
	Delay_Init();
	Buzzer_Init();
	Key_Init ();
	OLED_Init ();
	DS18B20_Init();
	Heater_PWM_Init();
	 // 2. 初始化 PID
	PID_Init(&pid, 8.0f, 0.5f, 1.5f);//给 PID 自动控温系统初始化、调参数
    PID_SetTarget(&pid, target_temp);//告诉 PID：你要加热到多少度！
	 // 3. 设置初始音量
    Buzzer_SetVolume(volume);
	// 4. 设置初始倒计时（默认1小时）
    SetCountdown(timer_hours);
	// 5. 开机画面
    OLED_Clear();
    OLED_ShowString(2, 1, "Smart Coaster");
    Buzzer_Beep(200);
    Delay_ms(1500);
    OLED_Clear();
	// 6. 显示主界面
    ShowMainScreen();
	 // 7. 主循环
	while(1)
	{
		static uint32_t second_tick = 0; 
		current_tick = Delay_GetTick();
		//把 “当前系统时间” 读出来，存到 current_tick 里
		if(current_tick - last_tick >= 500)//判断：距离上次执行，是否过去了 500 毫秒
        {
            last_tick = current_tick;// 1. 更新时间：记录“这次执行的时刻”
            current_temp = DS18B20_GetTemp();//2. 读取当前温度（传感器采集）
            heater_power = PID_Calculate(&pid, current_temp);// 3. PID计算：该用多大功率加热
            Heater_SetPower(heater_power);// 4. 控制加热器工作
            // 更新显示
            ShowMainScreen();
        }
        if(current_tick - second_tick >= 1000)//判断：距离上次执行，是否过去 1 秒
        {
            second_tick = current_tick; // 刷新：记录“现在”作为新的起点
            UpdateCountdown();//更新倒计时
            ShowMainScreen();  // 倒计时变化，更新显示
        }
        // ===== 按键检测（随时响应） =====
        key = Key_GetNum();
        if(key != KEY_NONE)
        {
            HandleKeyPress(key);//控制按键按下
            ShowMainScreen();  // 按键后立即更新显示
        }
		 Delay_ms(10);  // 短暂延时，防止CPU占用过高
    }
}
