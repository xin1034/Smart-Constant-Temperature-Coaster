#ifndef __BUZZER_H
#define __BUZZER_H

#include "stm32f10x.h"      //含所有外设头文件
void Buzzer_Init(void);
void Buzzer_SetVolume(uint8_t percent);
uint8_t Buzzer_GetVolume(void);
void Buzzer_VolumeUp(void);
void Buzzer_VolumeDown(void);
void Buzzer_Beep(uint16_t ms);
void Buzzer_Reminder(void);

#endif
