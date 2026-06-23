#ifndef MOTOR_PID_H_
#define MOTOR_PID_H_

struct PIDController{
	float P; //比例增益(P环增益)
	float I; //积分增益（I环增益）
	float D; //微分增益（D环增益）
	float output_ramp;
	float limit;
    float error_prev; //!< 最后的跟踪误差值
    float output_prev;  //!< 最后一个 pid 输出值
    float integral_prev; //!< 最后一个积分分量值
	  float time; //!<时间系数
};
float PID_operator(float error, struct PIDController* pid);
#endif /* INC_PID_H_ */
