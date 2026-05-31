#ifndef __OLED_H
#define __OLED_H

void OLED_I2C_Init(void); //初始化I2C
void OLED_Init(void);//初始化OLED
void OLED_I2C_Start(void);//起始信号
void OLED_I2C_Stop(void);//停止信号
void OLED_I2C_SendByte(uint8_t data);//发送数据
void OLED_I2C_WaitAck(void);//等待应答
void OLED_WriteCommand(uint8_t Command);//写命令
void OLED_WriteData(uint8_t Data);//写数据
void OLED_SetCursor(uint8_t X, uint8_t Y);//设置光标位置
void OLED_Clear(void);//清屏
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);//显示单个字符
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);//显示字符串
uint32_t OLED_Pow(uint32_t X, uint32_t Y);//10的次方
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);//十进制显示数字
void OLED_ShowProgressBar(uint8_t Line, uint8_t Column, uint8_t width, uint8_t percent);//显示进度条

#endif
