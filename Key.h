#ifndef __KEY_H
#define __KEY_H

//按键定义
#define KEY_NONE       0 //代表没有按键被按下
#define KEY_UP         1 //温度+
#define KEY_DOWN       2  //-
#define KEY_SET        3 //定时
#define KEY_VOL_UP     4 //音量+
#define KEY_VOL_DOWN   5 //-

void Key_Init(void);
uint8_t Key_GetNum(void );
		
	
#endif
