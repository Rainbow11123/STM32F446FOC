#include "driver.h"
#include "foc.h"
#include "lowpass_filter.h"
#include "motor_pid.h"
#include "adc.h"
#include "svpwm.h"
#include "AS5047P.h"
#include "GetPhaseCurrent.h"
#include "data.h"
//编码器速度计算相关变量
float hSpeed_Buffer[SPEED_BUFFER_SIZE]; //数组环变量
float Speed_Buffer[SPEED_BUFFER_SIZE1];//求平均速度
//float hPrevious_angle,h_angle;  //h_angle当前角度
static u8 bSpeed_Buffer_Index = 0;
static u16 Speed_Buffer_Index = 0;
//float velocity_close=70.f;  //速度环设定值
//float angle_close=6.0f;  //位置环设定值
//float current_close=0.0f;  //电流环设定值
float contorller_Vout=0;  //速度环pid输出值
float contorller_Iout=0;  //电流环pid输出值
float contorller_Aout=0;  //位置环pid输出值
//u8 DFOC_alignSensor_flag=0; //校准完成标志 //1代表校准完


struct PIDController pid_currcontroller = {.P=2.05,.I=0.2,.D=0.0,.output_ramp=150.0,.limit=6.9282f,.error_prev=0,.output_prev=0,.integral_prev=0,.time=Ts_setcurrent};
struct PIDController pid_anglcontroller = {.P=40.00,.I=7.5,.D=0.0,.output_ramp=2000.0,.limit=70,.error_prev=0,.output_prev=0,.integral_prev=0,.time=Ts_setangle};
//pid参数  D高了容易静止震动 调速度设置周期变化速率要调


//使用速度闭环
//struct PIDController pid_velocontroller = {.P=2.35,.I=0.18,.D=0.10,.output_ramp=5.5,.limit=2.5f,.error_prev=0,.output_prev=0,.integral_prev=0,.time=Ts_setvelocity};
//使用位置闭环
struct PIDController pid_velocontroller = {.P=0.04,.I=0.01,.D=0.0,.output_ramp=40.0,.limit=6,.error_prev=0,.output_prev=0,.integral_prev=0,.time=Ts_setvelocity};



//电机初始化
void motor_init(void)
{
	//PWM初始化
	HAL_TIMEx_PWMN_Start(&htim1,TIM_CHANNEL_1);//开启互补pwm
  HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
	HAL_TIMEx_PWMN_Start(&htim1,TIM_CHANNEL_2);//开启互补pwm
  HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);
	HAL_TIMEx_PWMN_Start(&htim1,TIM_CHANNEL_3);//开启互补pwm
  HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_3);
		
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1,0);
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2,0);
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3,0);
	//bsp_as5600Init(); //使用就开启
	AS5047P_Init();
	LowPassFilter_Init(Ts_velocity);  //开环和力矩模式不开
  //通道4触发ADC采样
  calibrateOffsets();
	GetPhaseCurrent_Init();
  HAL_TIM_Base_Start_IT(&htim2);   //最后使能
	
	HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_4);//开启通道四
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4,2);
}

void DFOC_alignSensor()   //校准需要优化
{ 
	V_Component2 Init_Input;
	Init_Input.V_Component1=5;
	Init_Input.V_Component2=0;
//	setPhaseVoltage(Init_Input,1*M_PI);  
//	HAL_Delay(1000);
  SVPWMsetPhaseVoltage(Init_Input,1.5f*M_PI);   //起劲 
	HAL_Delay(500);
	Init_Input.V_Component1=0;
	//zero_electric_angle=electricalAngle(bsp_as5600GetAngle(),POLE_PAIR);  //更新角度，方便下面电角度读取
	zero_electric_angle=electricalAngle(AS5047P_GetAngle(),POLE_PAIR);  //更新角度，方便下面电角度读取
  SVPWMsetPhaseVoltage(Init_Input,1.5f*M_PI);  //松劲（解除校准）
	DFOC_alignSensor_flag=1; //校准完成
  //Serial.print("0电角度：");Serial.println(zero_electric_angle);
}

// 设置PWM到控制器输出
void setPwm(float Ua, float Ub, float Uc) {
  // 限制上限
  Ua = _constrain(Ua, 0.0f, voltage_power_supply);
  Ub = _constrain(Ub, 0.0f, voltage_power_supply);
  Uc = _constrain(Uc, 0.0f, voltage_power_supply);
  // 计算占空比
  // 限制占空比从0到1
  float dc_a = _constrain(Ua / voltage_power_supply, 0.0f , 1.0f );
  float dc_b = _constrain(Ub / voltage_power_supply, 0.0f , 1.0f );
  float dc_c = _constrain(Uc / voltage_power_supply, 0.0f , 1.0f );

  //写入PWM到PWM 0 1 2 通道
	TIM1->CCR1 = (u32) roundf(dc_a*(PWM_PERIOD+1));   //period为ARR值
	TIM1->CCR2 = (u32) roundf(dc_b*(PWM_PERIOD+1));
	TIM1->CCR3 = (u32) roundf(dc_c*(PWM_PERIOD+1));
}
void calibrateOffsets() //求运放偏移电压初始化操作
{
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1,1000);
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2,1000);
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3,1000);
}
void SPWMsetPhaseVoltage(V_Component2 Ipark_Input,float angle_el) {
	V_Component2 tmp2;
	V_Component3 tmp3;
	tmp2=Ipark (Ipark_Input,angle_el);
	tmp3=Iclerk (tmp2);
  setPwm(tmp3.V_Component1,tmp3.V_Component2,tmp3.V_Component3);
}
void SVPWMsetPhaseVoltage(V_Component2 Ipark_Input,float angle_el) {
	V_Component2 tmp2;
	tmp2=Ipark (Ipark_Input,angle_el);
	SVPWM_3ShuntCalcDutyCycles(tmp2);
}
float electricalAngle(float shaft_angle,u8 pole_pairs)
{
	return DIR*shaft_angle*pole_pairs-zero_electric_angle;  
}
 /*开环速度*/
void velocityopenloop(float target_velocity,V_Component2 Ipark_Input)
{
	static float shaft_angle=0;
	target_velocity=target_velocity*M_PI*2;
	shaft_angle = _normalizeAngle(shaft_angle + target_velocity*(Ts_Tim1));  //旋转的机械角度
	SVPWMsetPhaseVoltage(Ipark_Input,electricalAngle(shaft_angle,POLE_PAIR));
}
 /*闭环力矩*/
void torquecloseloop(V_Component2 Ipark_Input,float angle_filter)
{
	SVPWMsetPhaseVoltage(Ipark_Input,electricalAngle(angle_filter,POLE_PAIR));  
}
 /*位置闭环--位置力矩*/
void anglecloseloop1(float angle_close,float angle_filter)
{
	contorller_Vout=PID_operator(angle_close-angle_filter,&pid_anglcontroller);
	V_Component2 Ipark_Input;
	Ipark_Input.V_Component1=contorller_Vout;
	Ipark_Input.V_Component2=0;
	torquecloseloop(Ipark_Input,angle_filter);
}
 /*位置闭环--位置速度*/
void anglecloseloop2(float angle_filter)
{
	//velocitycloseloop(angle_filter);//力矩环
	velocity_close=contorller_Aout;
	velocitycloseloop2(angle_filter);//电流环
}
//求解速度
float velocity_solve(float angle,float Time_velo)
{
	u16 i;
	static float angle_prev=0,velocity=0;
	velocity=(angle-angle_prev)/Time_velo;
	velocity=LowPassFilter_Operator(velocity,&LowPass_velocity); //取滤波后的速度
	hSpeed_Buffer[bSpeed_Buffer_Index]=velocity;  //每次数组存储滤波后的速度
	bSpeed_Buffer_Index++;
	if (bSpeed_Buffer_Index == SPEED_BUFFER_SIZE) 
  {
    bSpeed_Buffer_Index = 0;
  }
	
	for (i=0;i<SPEED_BUFFER_SIZE;i++)
    {
    velocity += hSpeed_Buffer[i];
    }
	velocity /= (SPEED_BUFFER_SIZE);
	angle_prev=angle;
	return velocity;
		
}
LowPassFilter_para LowPass_velocity1={0.75,0};
float velocity_solve1(float angle,float Time_velo)
{
	u16 i;
	static float angle_prev=0,velocity=0;
	velocity=(angle-angle_prev)/Time_velo;
	velocity=LowPassFilter_Operator(velocity,&LowPass_velocity1); //取滤波后的速度
	Speed_Buffer[Speed_Buffer_Index]=velocity;  //每次数组存储滤波后的速度
	Speed_Buffer_Index++;
	if (Speed_Buffer_Index == SPEED_BUFFER_SIZE1) 
  {
    Speed_Buffer_Index = 0;
  }
	
	for (i=0;i<SPEED_BUFFER_SIZE1;i++)
    {
    velocity += Speed_Buffer[i];
    }
	velocity /= (SPEED_BUFFER_SIZE1);
	angle_prev=angle;
	return velocity;
}
 /*速度闭环力矩*/
void velocitycloseloop(float angle_filter)
{
	V_Component2 Ipark_Input;
	Ipark_Input.V_Component1=contorller_Vout; 
	Ipark_Input.V_Component2=0; 
  torquecloseloop(Ipark_Input,angle_filter);  
}
 /*速度闭环电流力矩*/
void velocitycloseloop2(float angle_filter)
{
	V_Component2 Ipark_Input; 
	cal_Iq_Id(angle_filter);
	PID_current_closeSet();
	//放在PID后面
	Ipark_Input.V_Component1=contorller_Vout; 
	Ipark_Input.V_Component2=0;
    torquecloseloop(Ipark_Input,angle_filter);  
}

//速度闭环pid
void PID_velocity_closeSet()
{
	//如果是电流环
	contorller_Iout=PID_operator(velocity_close-hRot_Speed,&pid_velocontroller);	
	//如果没有电流环
	//contorller_Vout=PID_operator(velocity_close-hRot_Speed,&pid_velocontroller);	
}
//电流环pid
void PID_current_closeSet()
{
	contorller_Vout=PID_operator(contorller_Iout-hRot_current,&pid_currcontroller);	
}
//位置闭环pid
void PID_anglecloseloopSet()
{
	contorller_Aout=PID_operator(angle_close-h_angle,&pid_anglcontroller);	
}