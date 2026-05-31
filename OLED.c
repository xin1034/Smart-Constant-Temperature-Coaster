#include "stm32f10x.h"
#include "OLED_Font.h"
#include "Delay.h"
#include "OLED.h"


/*引脚配置*/
#define OLED_W_SCL(x)		GPIO_WriteBit(GPIOB, GPIO_Pin_6, (BitAction)(x))
#define OLED_W_SDA(x)		GPIO_WriteBit(GPIOB, GPIO_Pin_7, (BitAction)(x))
#define OLED_R_SDA          GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_7)//读取SDA引脚的电平（用于检测应答）

/*引脚初始化*/
void OLED_I2C_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;//开漏输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
 	GPIO_Init(GPIOB, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
 	GPIO_Init(GPIOB, &GPIO_InitStructure);
	//初始状态
	OLED_W_SCL(1);
	OLED_W_SDA(1);
}

/**
  * @brief  I2C开始
  * @param  无
  * @retval 无
  */
//起始信号
void OLED_I2C_Start(void)
{
	OLED_W_SDA(1);//空闲
	OLED_W_SCL(1);//空闲
	Delay_us(5);//让电平稳定
	OLED_W_SDA(0);//SDA从1-0跳变 产生起始信号
	Delay_us(5);
	OLED_W_SCL(0);//拉低时钟，为发送数据做准备
	Delay_us(5);
}

/**
  * @brief  I2C停止
  * @param  无
  * @retval 无
  */
void OLED_I2C_Stop(void)
{
	OLED_W_SDA(0);
	Delay_us(5);
	OLED_W_SCL(1);//屏幕读取
	Delay_us(5);
	OLED_W_SDA(1);//发送结束
	Delay_us(5);
}

/**
  * @brief  I2C发送一个字节
  * @param  Data 要发送的一个字节
  * @retval 无
  */
void OLED_I2C_SendByte(uint8_t data)
{
	uint8_t i;
	for (i = 0; i < 8; i++)
	{		//当前位数据固定在数据线 SDA 上，电平稳定不变
		//高电平阶段：数据保持稳定，，专门留给从机读取判定
		OLED_W_SDA(!!(data & (0x80 >> 7)));//0x80是从最高位开始取 二进制1000 0000
		Delay_us(2);  
		OLED_W_SCL(1);//时钟线拉高收数据
		Delay_us(5);
		OLED_W_SCL(0);//再拉低发数据
		Delay_us(2);
		data<<= 1;//左移一位，准备下一个位
	}
}

//等待应答信号
void OLED_I2C_WaitAck(void)
{
	OLED_W_SDA (1);//释放SDA，让OLED控制
	Delay_us(2);
    OLED_W_SCL(1);//拉高时钟，I2C 规定：SCL=1 时 OLED 必须回复应答
    Delay_us(5);
	
	while(OLED_R_SDA );//R是读取SDA电平，等SDA变成0才继续
	
	OLED_W_SCL(0);//拉低时钟，结束应答
    Delay_us(2);
}


/**
  * @brief  OLED写命令
  * @param  Command 要写入的命令
  * @retval 无
  */
void OLED_WriteCommand(uint8_t Command)
{
	OLED_I2C_Start();
	OLED_I2C_SendByte(0x78);	//从机地址
	OLED_I2C_WaitAck(); 
	OLED_I2C_SendByte(0x00);		//写命令，接下来是命令
	OLED_I2C_WaitAck(); 
	OLED_I2C_SendByte(Command); 
	OLED_I2C_WaitAck(); 
	OLED_I2C_Stop();
}

/**
  * @brief  OLED写数据
  * @param  Data 要写入的数据
  * @retval 无
  */
void OLED_WriteData(uint8_t Data)
{
	OLED_I2C_Start();
	OLED_I2C_SendByte(0x78);		//从机地址
	OLED_I2C_WaitAck(); 
	OLED_I2C_SendByte(0x40);		//写数据，接下来是数据
	OLED_I2C_WaitAck(); 
	OLED_I2C_SendByte(Data);
	OLED_I2C_WaitAck(); 
	OLED_I2C_Stop();
}

/**
  * @brief  OLED设置光标位置
  * @param  Y 以左上角为原点，向下方向的坐标，范围：0~7
  * @param  X 以左上角为原点，向右方向的坐标，范围：0~127
  * @retval 无
  */
void OLED_SetCursor(uint8_t X, uint8_t Y)
{
	OLED_WriteCommand(0xB0 | Y);        // 设置页地址 Y
	OLED_WriteCommand(0x00 | (X&0x0F)); // 设置列地址低4位
	OLED_WriteCommand(0x10 | (X>>4));   // 设置列地址高4位
}

/**
  * @brief  OLED初始化
  * @param  无
  * @retval 无
  */
void OLED_Init(void)
{
	uint32_t i, j;
	
	for (i = 0; i < 1000; i++)			//上电延时
	{
		for (j = 0; j < 1000; j++);
	}
	
	OLED_I2C_Init();			//端口初始化
	
	OLED_WriteCommand(0xAE);	//关闭显示
	
	OLED_WriteCommand(0xD5);	//设置显示时钟分频比/振荡器频率
	OLED_WriteCommand(0x80);
	
	OLED_WriteCommand(0xA8);	//设置多路复用率
	OLED_WriteCommand(0x3F);
	
	OLED_WriteCommand(0xD3);	//设置显示偏移
	OLED_WriteCommand(0x00);
	
	OLED_WriteCommand(0x40);	//设置显示开始行
	
	OLED_WriteCommand(0x8D); //  电荷泵（I2C必须开）
    OLED_WriteCommand(0x14); //    0x14=开启
	
	OLED_WriteCommand(0x20); // 7. 寻址模式
    OLED_WriteCommand(0x02); //    0x02=页寻址（常用）
	
	OLED_WriteCommand(0xA1);	//设置左右方向，0xA1正常 0xA0左右反置
	
	OLED_WriteCommand(0xC8);	//设置上下方向，0xC8正常 0xC0上下反置

	OLED_WriteCommand(0xDA);	//设置COM引脚硬件配置
	OLED_WriteCommand(0x12);
	
	OLED_WriteCommand(0x81);	//设置对比度控制
	OLED_WriteCommand(0xCF);

	OLED_WriteCommand(0xD9);	//设置预充电周期
	OLED_WriteCommand(0xF1);

	OLED_WriteCommand(0xDB);	//设置VCOMH取消选择级别
	OLED_WriteCommand(0x30);

	OLED_WriteCommand(0xA4);	//设置整个显示打开/关闭

	OLED_WriteCommand(0xA6);	//设置正常/倒转显示

	OLED_WriteCommand(0x8D);	//设置充电泵
	OLED_WriteCommand(0x14);

	OLED_WriteCommand(0xAF);	//开启显示
		
	OLED_Clear();				//OLED清屏
}

/**
  * @brief  OLED清屏
  * @param  无
  * @retval 无
  */
void OLED_Clear(void)
{  
	uint8_t i, j; //j=遍历页0-7 i=遍历列0-127
	for (j = 0; j < 8; j++)
	{
		OLED_SetCursor(j,0);//把写入位置移动到：第 j 页、第 0 列。
		for(i = 0; i < 128; i++)
		{
			OLED_WriteData(0x00);
		}
	}
}

/**
  * @brief  OLED显示一个字符
  * @param  Line 行位置，范围：1~4
  * @param  Column 列位置，范围：1~16
  * @param  Char 要显示的一个字符，范围：ASCII可见字符
  * @retval 无
  */
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char)
{      	
	uint8_t i;
	OLED_SetCursor((Line - 1) * 2, (Column - 1) * 8);		//设置光标位置在上半部分
	//页   = (行号 - 1) × 2      （因为1个字符占2页）
    //列 = (列号 - 1) × 8      （因为1个字符宽8列）
	for (i = 0; i < 8; i++)
	{
		OLED_WriteData(OLED_F8x16[Char - ' '][i]);			//显示上半部分内容
	}
	OLED_SetCursor((Line - 1) * 2 + 1, (Column - 1) * 8);	//设置光标位置在下半部分
	for (i = 0; i < 8; i++)
	{
		OLED_WriteData(OLED_F8x16[Char - ' '][i + 8]);		//显示下半部分内容
	}
}

/**
  * @brief  OLED显示字符串
  * @param  Line 起始行位置，范围：1~4
  * @param  Column 起始列位置，范围：1~16
  * @param  String 要显示的字符串，范围：ASCII可见字符
  * @retval 无
  */
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i++)
	{
		OLED_ShowChar(Line, Column + i, String[i]);
	}
}

/**
  * @brief  OLED次方函数
  * @retval 返回值等于X的Y次方
  */
uint32_t OLED_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;
	while (Y--)
	{
		Result *= X;
	}
	return Result;
}

/**
  * @brief  OLED显示数字（十进制，正数）
  * @param  Line 起始行位置，范围：1~4
  * @param  Column 起始列位置，范围：1~16
  * @param  Number 要显示的数字，范围：0~4294967295
  * @param  Length 要显示数字的长度，范围：1~10
  * @retval 无
  */
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i, Number / OLED_Pow(10, Length - i - 1) % 10 + '0');
	}
}

//显示进度条 [=====     ]
void OLED_ShowProgressBar(uint8_t Line, uint8_t Column, uint8_t width, uint8_t percent)
{
    uint8_t i;
    uint8_t fill = width * percent / 100;
    
    if(fill > width - 2) fill = width - 2;
    
    OLED_ShowChar(Line, Column, '[');
    for(i = 0; i < width - 2; i++)
    {
        if(i < fill)
            OLED_ShowChar(Line, Column + 1 + i, '=');
        else
            OLED_ShowChar(Line, Column + 1 + i, ' ');
    }
    OLED_ShowChar(Line, Column + width - 1, ']');
}
