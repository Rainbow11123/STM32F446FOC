#include "motor_pid.h"
#include "main.h"

/* ==========================================================================
 * 调试变量（用于监控PID各环节输出）
 * ========================================================================== */
float Vattta1 = 0.0f;   /* 速度/电流环 P 项 */
float Vattta2 = 0.0f;   /* 速度/电流环 I 项 */
float Vattta3 = 0.0f;   /* 速度/电流环 D 项 */
float Vattta4 = 0.0f;   /* 速度/电流环 输出变化率 */
float Vattta5 = 0.0f;   /* 速度/电流环 最终输出 */

float Aattta1 = 0.0f;   /* 位置环 P 项 */
float Aattta2 = 0.0f;   /* 位置环 I 项 */
float Aattta3 = 0.0f;   /* 位置环 D 项 */
float Aattta4 = 0.0f;   /* 位置环 输出变化率 */
float Aattta5 = 0.0f;   /* 位置环 最终输出 */

/* ==========================================================================
 * PID控制器运算
 * @param error  当前误差（目标值 - 反馈值）
 * @param pid    PID控制器参数结构体指针
 * @retval PID输出值
 * @note  采用Tustin离散积分，带输出限幅和变化率限制
 * ========================================================================== */
float PID_operator(float error, struct PIDController *pid)
{
    /* 1. 比例项 */
    float proportional = pid->P * error;
    if (pid->time == Ts_setcurrent)
        Vattta1 = proportional;

    /* 2. 积分项（Tustin变换法：梯形积分） */
    float integral = pid->integral_prev + pid->I * pid->time * 0.5f * (error + pid->error_prev);
    integral = _constrain(integral, -pid->limit, pid->limit);
    if (pid->time == Ts_setcurrent)
        Vattta2 = integral;

    /* 3. 微分项（后向差分法） */
    float derivative = pid->D * (error - pid->error_prev) / pid->time;
    if (pid->time == Ts_setcurrent)
        Vattta3 = derivative;

    /* 4. 求和 */
    float output = proportional + integral + derivative;
    output = _constrain(output, -pid->limit, pid->limit);

    /* 5. 输出变化率限制（防止突变） */
    if (pid->output_ramp > 0.0f)
    {
        float output_rate = (output - pid->output_prev) / pid->time;
        if (output_rate > pid->output_ramp)
        {
            output = pid->output_prev + pid->output_ramp * pid->time;
        }
        else if (output_rate < -pid->output_ramp)
        {
            output = pid->output_prev - pid->output_ramp * pid->time;
        }
        if (pid->time == Ts_setcurrent)
            Vattta4 = output_rate;
    }

    /* 6. 更新状态 */
    pid->integral_prev = integral;
    pid->output_prev = output;
    pid->error_prev = error;

    if (pid->time == Ts_setcurrent)
        Vattta5 = output;

    return output;
}