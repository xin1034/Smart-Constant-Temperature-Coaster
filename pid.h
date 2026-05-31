#ifndef _PID_H
#define _PID_H

typedef struct 
{
	float Kp;//反应快不快
	float Ki;//稳不稳
	float Kd;//抗波动
	
	int target;//目标温度
	int error;//误差 目标温度-当前温度
	int last_error;
	int integral;//积分，误差累加起来
	
	int output;//输出值 控制加热/制冷功率
	//output = 100 → 全力加热 output = 50 → 一半功率 output = 0 → 停止加热
	int max_output;//输出上限
	int max_integral;//积分限幅（防止失控）
}PID_TypeDef;
void PID_Init(PID_TypeDef *pid,float Kp,float Ki,float Kd);
void PID_SetTarget(PID_TypeDef *pid,int target);
int PID_Calculate(PID_TypeDef *pid,int current);
#endif
