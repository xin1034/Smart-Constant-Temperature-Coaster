#ifndef _DS18B20_H
#define _DS18B20_H

void DS18B20_Mode_OD(void );
void DS18B20_Mode_IPU(void );
void DS18B20_Init(void );
uint8_t DS18B20_Reset(void );
void DS18B20_WriteByte(uint8_t data);
uint8_t DS18B20_ReadByte(void );
int DS18B20_GetTemp(void );

#endif
