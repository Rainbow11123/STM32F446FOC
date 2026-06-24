#ifndef MOTOR_PID_H_
#define MOTOR_PID_H_

/* ==========================================================================
 * PID控制器结构体
 * ========================================================================== */
struct PIDController {
    float P;              /* 比例增益（P系数） */
    float I;              /* 积分增益（I系数） */
    float D;              /* 微分增益（D系数） */
    float output_ramp;    /* 输出变化率限制（单位：/秒），0表示禁用 */
    float limit;          /* 输出限幅（绝对值） */
    float error_prev;     /* 上一次误差值 */
    float output_prev;    /* 上一次输出值 */
    float integral_prev;  /* 上一次积分累加值 */
    float time;           /* 控制周期（秒） */
};

/* ==========================================================================
 * 函数声明
 * ========================================================================== */

/* PID控制器运算 */
float PID_operator(float error, struct PIDController *pid);

#endif /* MOTOR_PID_H_ */