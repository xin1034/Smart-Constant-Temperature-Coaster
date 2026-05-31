#include "stm32f10x.h"
#include "Delay.h"

/**
  * @brief  微秒级延时
  * @param  xus 延时时长，范围：0~233015
  * @retval 无
  */
static uint32_t systick_ms = 0; //定义一个永久保存的全局毫秒计数器，一开始等于 0。

void Delay_Init(void )
{
	SysTick_CLKSourceConfig (SysTick_CLKSource_HCLK_Div8);//选择hclk/8 降低频率，避免溢出，降低功耗
	SysTick_Config(SystemCoreClock / 8000);
}

void Delay_us(uint32_t xus)
{
	SysTick->LOAD = 9 * xus;				//设置定时器重装值，定时器从多少开始倒数
	//倒计时9*微秒数 这么多次，9MHZ表示1微妙需要数9下
	SysTick->VAL = 0x00;					//清空当前计数值
	SysTick->CTRL = 0x00000005;				//设置时钟源为HCLK/8，启动定时器
//二进制是0101 第0位=1 开启定时器
	         //第2位=0 HCLK/8分频
	while(!(SysTick->CTRL & 0x00010000));	//等待计数到0
	       //countflag标志位是第16位，！表示取反
	SysTick->CTRL = 0x00000004;				//关闭定时器
	//二进制0100 第0位=0 关闭定时器 第2位=0 保持8分频
	SysTick->VAL = 0x00;//再次清零，保持干净
}

/**
  * @brief  毫秒级延时
  * @param  xms 延时时长，范围：0~4294967295
  * @retval 无
  */
void Delay_ms(uint32_t xms)
{
	while(xms--)
	{
		Delay_us(1000);//这里的xus值会自动带到上面第17行load里面去计算，得到9000
	}
}
 
/**
  * @brief  秒级延时
  * @param  xs 延时时长，范围：0~4294967295
  * @retval 无
  */
void Delay_s(uint32_t xs)
{
	while(xs--)
	{
		Delay_ms(1000);
	}
} 
// 获取系统毫秒数（非阻塞用）
uint32_t Delay_GetTick(void)
{
    return systick_ms;
}

// SysTick 中断处理函数（每1ms调用一次）
void SysTick_Handler(void)// 系统定时器中断函数，事件触发时自动跑的函数。
{
    systick_ms++;
}
