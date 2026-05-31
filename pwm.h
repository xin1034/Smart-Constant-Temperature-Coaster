#ifndef _PWM_H
#define _PWM_H

#include "stm32f10x.h"                  // Device header

void PWM_Init(void);
void PWM_SetVolume(uint8_t percent);
void PWM_ON(void);
void PWM_OFF(void);

#endif
