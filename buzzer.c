#include "Buzzer.h"
#include "PWM.h"
#include "Delay.h"


static uint8_t current_volume = 50; //静态变量

void Buzzer_Init(void)
{
    PWM_Init();                      // 初始化PWM
    PWM_SetVolume(current_volume);   // 设置默认音量
}
//设置音量
void Buzzer_SetVolume(uint8_t percent)
{
    if(percent > 100) percent = 100;
    current_volume = percent;
    PWM_SetVolume(current_volume);
}
// 获取当前音量
uint8_t Buzzer_GetVolume(void)
{
    return current_volume;
}
//音量+10
void Buzzer_VolumeUp(void)
{
    if(current_volume + 10 <= 100)
        current_volume += 10;
    else
        current_volume = 100;
    
    Buzzer_SetVolume(current_volume);
}
//音量-10
void Buzzer_VolumeDown(void)
{
    if(current_volume >= 10)
        current_volume -= 10;
    else
        current_volume = 0;
	 Buzzer_SetVolume(current_volume);
}

void Buzzer_Beep(uint16_t ms)
{
    PWM_ON();           // 打开蜂鸣器
    Delay_ms(ms);       // 保持响声
    PWM_OFF();          // 关闭蜂鸣器
}

/**
 * @brief 喝水提醒：嘀嘀嘀三声
 */
void Buzzer_Reminder(void)
{
    uint8_t i;
    for(i = 0; i < 3; i++)
    {
        Buzzer_Beep(200);   // 响200ms
        Delay_ms(150);      // 间隔150ms
    }
}
