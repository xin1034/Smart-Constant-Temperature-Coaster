#include "stm32f10x.h"                  // Device header
#include "delay.h"

#define DS18B20_PORT        GPIOA //端口
#define DS18B20_PIN         GPIO_Pin_0 //引脚

//宏定义
// 把 DS18B20 的 DQ 引脚 置为 低电平（0V）
#define DS18B20_DQ_OUT_LOW  GPIO_WriteBit(DS18B20_PORT, DS18B20_PIN, Bit_RESET)
// 把 DS18B20 的 DQ 引脚 置为 高电平（3.3V/5V）
#define DS18B20_DQ_OUT_HIGH GPIO_WriteBit(DS18B20_PORT, DS18B20_PIN, Bit_SET)
// 读取 DS18B20 的 DQ 引脚 当前电平（0 或 1）
#define DS18B20_DQ_IN       GPIO_ReadInputDataBit(DS18B20_PORT, DS18B20_PIN)

//切换输入输出模式，因为单总线要接受也要发送
void DS18B20_Mode_OD(void )
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct .GPIO_Mode=GPIO_Mode_Out_OD ;
	GPIO_InitStruct .GPIO_Pin=DS18B20_PIN ;
	GPIO_InitStruct .GPIO_Speed =GPIO_Speed_50MHz ;
	GPIO_Init(DS18B20_PORT,&GPIO_InitStruct );
}

void DS18B20_Mode_IPU(void )
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct .GPIO_Mode=GPIO_Mode_IPU ;
	GPIO_InitStruct .GPIO_Pin=DS18B20_PIN ;
	GPIO_Init(DS18B20_PORT,&GPIO_InitStruct );
}

//初始化
void DS18B20_Init(void )
{
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA,ENABLE);
	DS18B20_Mode_OD();// 默认切换为输出
	DS18B20_DQ_OUT_HIGH ;//高电平
}

//复位传感器
uint8_t DS18B20_Reset(void )
{
	uint8_t ack = 0; // 先默认：没有应答（0 = 没应答）
	DS18B20_Mode_OD(); //输出模式：单片机拉低总线，发起复位
	DS18B20_DQ_OUT_LOW ;
	Delay_ms (1);
	
	DS18B20_DQ_OUT_HIGH ;//释放总线
	Delay_us(50);
	
	DS18B20_Mode_IPU ();
	if(DS18B20_DQ_IN ==0) //读取DS18B20的 DQ 引脚 当前电平=0
	{
		ack=1; // 检测到传感器在线
	}
	Delay_ms (2);
	return ack ;
}

//写一个字节,8位数据
void DS18B20_WriteByte(uint8_t data)
{
	uint8_t i;
	DS18B20_Mode_OD ();
	for(i=0;i<8;i++)
	{
		DS18B20_DQ_OUT_LOW ;// 先拉低总线，表示“开始发一位数据”
		Delay_us (2);
	
	// 判断当前要发的位是 0 还是 1
		if(data & 0x01)//取数据最后一位
			DS18B20_DQ_OUT_HIGH ;//如果是 1 → 释放总线（高电平）
		else
			DS18B20_DQ_OUT_LOW ;
		Delay_us (60);//保持电平 60us（DS18B20 规定）
		DS18B20_DQ_OUT_HIGH ;//准备发下一位
		data >>=1;//因为取数据最后一位，所以让数据右移一位
	}
}

//读一个字节
uint8_t DS18B20_ReadByte(void )
{
	uint8_t i,data =0;// 用来保存读到的 8 位数据，初始值 0
	for(i=0;i<8;i++)
	{
		// 单片机发“读起始信号”：先切输出模式，拉低总线 2us
        // 作用：告诉传感器 → 我要读一位数据了！准备发！
		DS18B20_Mode_OD ();
		DS18B20_DQ_OUT_LOW ;
		Delay_us (2);
		DS18B20_DQ_OUT_HIGH ;//拉高
		DS18B20_Mode_IPU ();//切成输入模式
		Delay_us (10);//等待传感器把数据送上总线
		// 读取当前位：
        // 如果传感器发 1 → 总线是高电平 → DQ_IN=1
        // 如果传感器发 0 → 总线是低电平 → DQ_IN=0
		if(DS18B20_DQ_IN )//如果读到了 1，就把这个 1 存进 data 里；
		{
			data |=1<<i;//把第i位变成1 “|”把东西加进去
		}
		Delay_us (50);
	}
	return data;
}

//读取温度
int DS18B20_GetTemp(void )
{
	uint8_t tempL,tempH;
	uint16_t temp;
	float temp_float;
  	int temp_int;   //给oled显示
	
	//第一步：复位
	DS18B20_Reset ();
	DS18B20_WriteByte (0xCC);//*0xCC = 跳过传感器地址。只用一个传感器时，必须先发这个指令
	DS18B20_WriteByte(0x44);
	Delay_ms (750);
	DS18B20_Reset ();
	DS18B20_WriteByte (0xCC);
	DS18B20_WriteByte (0xBE);
	//读取温度
	tempL =DS18B20_ReadByte ();
	tempH =DS18B20_ReadByte ();
	//把左右两边的数合在一起
	temp = (tempH  << 8) | tempL ;   // 拼接
	temp_float= temp * 0.0625;     // 算温度
	temp_int = (int)(temp_float + 0.5);//四舍五入取整数
    if(temp > 100) temp = 100;
    
    return temp_int;
}
