#include "motor_pid.h"
#include "main.h"
float Vattta1=0;
float Vattta2=0;
float Vattta3=0;
float Vattta4=0;
float Vattta5=0;

float Aattta1=0;
float Aattta2=0;
float Aattta3=0;
float Aattta4=0;
float Aattta5=0;
float PID_operator(float error, struct PIDController* pid){
	
	// P环
	float proportional = pid->P * error;
//	if(pid->time==Ts_setangle)
//	Aattta1=proportional;
//  if(pid->time==Ts_setvelocity)
//	Vattta1=proportional;
   if(pid->time==Ts_setcurrent)
	Vattta1=proportional;
	// Tustin 散点积分（I环）
	float integral = pid->integral_prev + pid->I*pid->time*0.5f*(error + pid->error_prev);
	integral = _constrain(integral, -pid->limit, pid->limit);
//	if(pid->time==Ts_setangle)
//	Aattta2=integral;
//  if(pid->time==Ts_setvelocity)
//	Vattta2=integral;
     if(pid->time==Ts_setcurrent)
	Vattta2=integral;
	// D环（微分环节）
	float derivative = pid->D*(error - pid->error_prev)/pid->time;    //位置闭环存在轻微抖动
//	if(pid->time==Ts_setangle)
//	Aattta3=derivative;
//  if(pid->time==Ts_setvelocity)
//	Vattta3=derivative;
    if(pid->time==Ts_setcurrent)
	Vattta3=derivative;
	// 将P,I,D三环的计算值加起来
	float output = proportional + integral + derivative;
	output = _constrain(output, -pid->limit, pid->limit);
	if(pid->output_ramp > 0){
		// 对PID的变化速率进行限制
		float output_rate = (output - pid->output_prev)/pid->time;
		if (output_rate > pid->output_ramp)
			output = pid->output_prev + pid->output_ramp*pid->time;
		else if (output_rate < -pid->output_ramp)
			output = pid->output_prev - pid->output_ramp*pid->time;
//		if(pid->time==Ts_setangle)
//	Aattta4=output_rate;
//  if(pid->time==Ts_setvelocity)
//	Vattta4=output_rate;
    if(pid->time==Ts_setcurrent)
	Vattta4=output_rate;
	}
	// 保存值（为了下一次循环）
	pid->integral_prev = integral;
	pid->output_prev = output;
	pid->error_prev = error;
//	if(pid->time==Ts_setangle)
//	Aattta5=output;
//  if(pid->time==Ts_setvelocity)
//	Vattta5=output;
	if(pid->time==Ts_setcurrent)
	Vattta5=output;
	return output;
}
