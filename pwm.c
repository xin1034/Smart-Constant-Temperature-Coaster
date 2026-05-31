#include "PWM.h"
#include "Delay.h"

#define PERIOD_VALUE  4500 //pwm周期，控制蜂鸣器音量0-100
//固定频率 2000Hz
// 定时器时钟 = 72MHz / 8 = 9MHz = 9,000,000 Hz
// 周期值 = 9,000,000 / 2000 = 4500
void PWM_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;	//GPIO初始化
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure; //定时器初始化
	TIM_OCInitTypeDef TIM_OCInitStructure; //PWM初始化
						//oc=Output Compare 输出比较（PWM专业名字）
    
	//配置GPIO
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_TIM1, ENABLE); //开启时钟
   
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; //配置复用推挽输出，给TIM1用
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	//配置TIM1定时器
	TIM_TimeBaseInitStructure .TIM_Period=PERIOD_VALUE-1; 		//计数上限：决定pwm频率（音调）
	TIM_TimeBaseInitStructure .TIM_Prescaler=7;		//预分频器，8分频
	TIM_TimeBaseInitStructure .TIM_ClockDivision=0 ;	//时钟分频，只给数字滤波用，参数用于配置滤波器时钟
	TIM_TimeBaseInitStructure .TIM_CounterMode=	TIM_CounterMode_Up;		//计数器模式,选择向上计数
    TIM_TimeBaseInit (TIM1 ,&TIM_TimeBaseInitStructure );
	
	//开启自动重装载寄存器ARR
	TIM_ARRPreloadConfig (TIM1 ,ENABLE );
	
	//PWM 通道1配置，输出比较初始化
	TIM_OCInitStructure .TIM_OCMode=TIM_OCMode_PWM1; //输出比较模式，选择PWM模式1
	TIM_OCInitStructure .TIM_OutputState=TIM_OutputState_Enable;	//开启输出
	TIM_OCInitStructure. TIM_Pulse=PERIOD_VALUE/2;//默认占空比50%，相当于音量50
	TIM_OCInitStructure .TIM_OCPolarity =TIM_OCPolarity_High ;//高电平有效
	TIM_OC1Init(TIM1 ,&TIM_OCInitStructure );//将结构体变量交给TIM_OC1Init,配置TIM1的输出比较通道1
	
	//开启通道1的预装载功能CCR
	TIM_OC1PreloadConfig (TIM1 ,TIM_OCPreload_Enable );

	//启动定时器1 TIM1
	TIM_Cmd (TIM1 ,ENABLE );
	//初始关闭蜂鸣器（禁止pwm输出）静音
	TIM_CtrlPWMOutputs (TIM1 ,DISABLE );
}

//设置蜂鸣器音量
void PWM_SetVolume(uint8_t percent)
{
	uint32_t duty;
	if(percent > 100) percent = 100; //防止传入超过100的值，如果超过就限制为100
	//计算占空比比较值
    // duty = 周期值 × 音量% / 100
    // 例如：音量50%，duty = 4500 × 50 / 100 = 2250
	duty = PERIOD_VALUE * percent / 100;
	TIM1 ->CCR1=duty;//把计算好的音量放到预装载寄存器里面然后传给蜂鸣器
}

void PWM_ON(void) //发出声音
{
	TIM_CtrlPWMOutputs (TIM1 ,ENABLE );
}

void PWM_OFF(void) //关闭声音
{
	TIM_CtrlPWMOutputs (TIM1 ,DISABLE );
}
