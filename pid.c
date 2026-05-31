#include "stm32f10x.h"                  // Device header
#include "pid.h"

//初始化PID
void PID_Init(PID_TypeDef *pid,float Kp,float Ki,float Kd) //通过结构体的指针（也就是变量地址），后面的是告诉数值是多少
{
	pid ->Kp=Kp;//找到pid里kp的位置，然后把数值存进去
	pid ->Ki=Ki;
	pid -> Kd =Kd;
	
	pid ->target = 50;
	pid ->error =0;
	pid ->last_error =0;
	pid ->integral =0;
	pid ->output =0;
	
	pid ->max_output =100;
	pid ->max_integral =100;
}

//设置目标温度
void PID_SetTarget(PID_TypeDef *pid,int target)
{
	 if(target > 100) target = 100;
	
	pid ->target =target ;
	pid ->integral =0;//重置积分
}

//pid计算函数：PID_Calculate
int PID_Calculate(PID_TypeDef *pid,int current)// int current当前温度
{
	int derivative;
    float output_f;
	
	pid ->error =pid ->target - current ;//计算当前误差
	
	//积分累计
	pid ->integral +=pid ->error ;//把这次的误差累积到积分里
	if(pid ->integral >pid ->max_integral )
		pid ->integral =pid ->max_integral ;//如果积分大于最大限制，就强制等于最大限制
	if(pid->integral < -pid->max_integral)
        pid->integral = -pid->max_integral;
	
	//微分计算
	derivative=pid ->error-pid->last_error;//这次误差-上次误差
	//计算输出
	output_f=pid->Kp * pid->error + pid->Ki * pid->integral + pid->Kd * derivative;
	//比例+积分+微分=kp x 当前误差 + ki x 累计误差 + kd x 误差变化速度
	pid ->output=(int)output_f;//把输出的小数变成整数类型再存进pid里的output里面
	
	//输出功率
	if(pid ->output > pid->max_output)
		pid->output = pid->max_output;
	if(pid->output < 0)
        pid->output = 0;
	
	pid->last_error = pid->error;//把这次的误差当作上一次的误差存起来给下一次计算用
	return pid->output;
}
