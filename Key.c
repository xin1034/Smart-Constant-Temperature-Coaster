#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "key.h"

#define KEY_UP_PIN       GPIO_Pin_2    // UP按键连接PA2
#define KEY_DOWN_PIN     GPIO_Pin_3    // DOWN按键连接PA3
#define KEY_SET_PIN      GPIO_Pin_4    // SET按键连接PA4
#define KEY_VOL_UP_PIN   GPIO_Pin_5    // 音量+按键连接PA5
#define KEY_VOL_DOWN_PIN GPIO_Pin_6    // 音量-按键连接PA6

void Key_Init(void )//初始化
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA,ENABLE );//引入时钟
	
	GPIO_InitStructure .GPIO_Mode=GPIO_Mode_IPU ;//上拉输入
	GPIO_InitStructure .GPIO_Pin=KEY_UP_PIN | KEY_DOWN_PIN | KEY_SET_PIN | 
                              KEY_VOL_UP_PIN | KEY_VOL_DOWN_PIN;
	GPIO_InitStructure .GPIO_Speed =GPIO_Speed_50MHz ;
	GPIO_Init (GPIOA,&GPIO_InitStructure );
}

//按键获取键值
// 返回值：0=低电平，1=高电平
// == 0 表示按键被按下（低电平）
uint8_t Key_GetNum(void )
{   //检测KEY_UP_PIN PA2
	if(GPIO_ReadInputDataBit(GPIOA ,KEY_UP_PIN)==0)//0代表按键按下
	{
		Delay_ms(20);//按键按下消抖
		while(GPIO_ReadInputDataBit(GPIOA ,KEY_UP_PIN)==0);//按键松手
		Delay_ms(20);//按键松手消抖
		return 1;
	}
	 //检测KEY_DOWN_PIN PA3
	if(GPIO_ReadInputDataBit(GPIOA ,KEY_DOWN_PIN)==0)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOA ,KEY_DOWN_PIN)==0);
		Delay_ms(20);
		return 2;
	}
	 //检测KEY_SET_PIN  PA4
	if(GPIO_ReadInputDataBit(GPIOA ,KEY_SET_PIN )==0)
	{
		Delay_ms(20);
		while(GPIO_ReadInputDataBit(GPIOA ,KEY_SET_PIN )==0);
		Delay_ms(20);
		return 3;
	}
	if(GPIO_ReadInputDataBit(GPIOA , KEY_VOL_UP_PIN) == 0)
    {
        Delay_ms(20);
        while(GPIO_ReadInputDataBit(GPIOA , KEY_VOL_UP_PIN) == 0);
        Delay_ms(20);
        return 4;
    }
	if(GPIO_ReadInputDataBit(GPIOA , KEY_VOL_DOWN_PIN) == 0)
    {
        Delay_ms(20);
        while(GPIO_ReadInputDataBit(GPIOA , KEY_VOL_DOWN_PIN) == 0);
        Delay_ms(20);
        return 5;
    }
	return 0;//// 所有按键都是高电平，没有检测到按下
}
