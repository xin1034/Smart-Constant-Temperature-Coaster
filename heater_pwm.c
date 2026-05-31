#include "stm32f10x.h"                  // Device header
#include "heater_pwm.h"

#define HEATER_PWM_PORT     GPIOA
#define HEATER_PWM_PIN      GPIO_Pin_1
#define HEATER_TIM          TIM2 //加热器的定时器
#define HEATER_TIM_CHANNEL  TIM_Channel_2 //加热定时器通道的第二通道

//初始化加热pwm
void Heater_PWM_Init(void )
{
	GPIO_InitTypeDef GPIO_InitStruct; //引脚
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
	TIM_OCInitTypeDef TIM_OCInitStruct;
	
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA ,ENABLE );
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM2 ,ENABLE );
	
	GPIO_InitStruct .GPIO_Pin =HEATER_PWM_PIN ;
	GPIO_InitStruct .GPIO_Mode =GPIO_Mode_AF_PP ;
	GPIO_InitStruct .GPIO_Speed =GPIO_Speed_50MHz ;
	GPIO_Init (HEATER_PWM_PORT,&GPIO_InitStruct );
	
	TIM_TimeBaseStruct .TIM_Prescaler =72-1; 
	TIM_TimeBaseStruct .TIM_Period =1000-1;
	TIM_TimeBaseStruct .TIM_ClockDivision =0;
	TIM_TimeBaseStruct .TIM_CounterMode =TIM_CounterMode_Up ;
	TIM_TimeBaseInit (HEATER_TIM ,&TIM_TimeBaseStruct );
	
	TIM_OCInitStruct .TIM_OCMode =TIM_OCMode_PWM1 ;
	TIM_OCInitStruct .TIM_OutputState =TIM_OutputState_Enable; 
	TIM_OCInitStruct .TIM_Pulse =0;
	TIM_OCInitStruct .TIM_OCPolarity =TIM_OCPolarity_High ;
	TIM_OC2Init(HEATER_TIM, &TIM_OCInitStruct);//把这些配置加载到定时器2的通道2
	//OC2 = Output Channel 2
	
	TIM_OC2PreloadConfig(HEATER_TIM, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(HEATER_TIM, ENABLE);
	
	TIM_Cmd (HEATER_TIM ,ENABLE );//启动定时器
}

//设置加热功率
void Heater_SetPower(int percent)
{
	uint32_t pulse;
	
	if(percent >100)percent =100;
	if(percent <0)percent =0;
	
	pulse =1000*percent /100; //占空比=周期x功率/100
	
	TIM2 -> CCR2 = pulse; // 定时器2里的通道2存放占空比pulse
  //结构体  结构体成员 
 //-> ：用于访问指针指向的结构体内部成员。
}
