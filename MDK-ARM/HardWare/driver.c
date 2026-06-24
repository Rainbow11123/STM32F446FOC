#include "driver.h"
#include "foc.h"
#include "lowpass_filter.h"
#include "motor_pid.h"
#include "adc.h"
#include "svpwm.h"
#include "AS5047P.h"
#include "GetPhaseCurrent.h"
#include "data.h"

/* ==========================================================================
 * 速度计算缓存区
 * ========================================================================== */
float hSpeed_Buffer[SPEED_BUFFER_SIZE];    /* 速度环速度滑动缓存区 */
float Speed_Buffer[SPEED_BUFFER_SIZE1];    /* 滤波平均速度滑动缓存区 */

static uint8_t bSpeed_Buffer_Index = 0;    /* 速度环缓存区索引 */
static uint16_t Speed_Buffer_Index = 0;    /* 滤波速度缓存区索引 */

/* ==========================================================================
 * PID控制器输出值
 * ========================================================================== */
float contorller_Vout = 0.0f;   /* 速度环PID输出值（用于电流环给定） */
float contorller_Iout = 0.0f;   /* 电流环PID输出值 */
float contorller_Aout = 0.0f;   /* 位置环PID输出值（用于速度环给定） */

/* ==========================================================================
 * PID控制器参数初始化
 * ========================================================================== */
/* 电流环PID参数 */
struct PIDController pid_currcontroller = {
    .P = 2.05f,
    .I = 0.2f,
    .D = 0.0f,
    .output_ramp = 150.0f,
    .limit = 6.9282f,
    .error_prev = 0.0f,
    .output_prev = 0.0f,
    .integral_prev = 0.0f,
    .time = Ts_setcurrent
};

/* 位置环PID参数 */
struct PIDController pid_anglcontroller = {
    .P = 40.00f,
    .I = 7.5f,
    .D = 0.0f,
    .output_ramp = 2000.0f,
    .limit = 70.0f,
    .error_prev = 0.0f,
    .output_prev = 0.0f,
    .integral_prev = 0.0f,
    .time = Ts_setangle
};

/* 速度环PID参数（位置闭环模式） */
struct PIDController pid_velocontroller = {
    .P = 0.04f,
    .I = 0.01f,
    .D = 0.0f,
    .output_ramp = 40.0f,
    .limit = 6.0f,
    .error_prev = 0.0f,
    .output_prev = 0.0f,
    .integral_prev = 0.0f,
    .time = Ts_setvelocity
};

/* ==========================================================================
 * 电机初始化
 * ========================================================================== */
void motor_init(void)
{
    /* PWM通道初始化：使能互补PWM输出 */
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);

    /* 初始占空比设为0 */
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 0);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 0);

    /* 磁编码器初始化 */
    AS5047P_Init();
    
    /* 低通滤波器初始化 */
    LowPassFilter_Init(Ts_velocity);

    /* 运放偏置电压校准 */
    calibrateOffsets();
    
    /* 相电流采样初始化 */
    GetPhaseCurrent_Init();

    /* 启动TIM2定时器中断（1ms周期） */
    HAL_TIM_Base_Start_IT(&htim2);

    /* 启动PWM通道4（用于其他控制） */
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 2);
}

/* ==========================================================================
 * 编码器角度校准
 * ========================================================================== */
void DFOC_alignSensor(void)
{
    V_Component2 Init_Input;
    Init_Input.V_Component1 = 5.0f;
    Init_Input.V_Component2 = 0.0f;

    /* 施加固定电压矢量，将转子定位到已知角度 */
    SVPWMsetPhaseVoltage(Init_Input, 1.5f * M_PI);
    HAL_Delay(500);

    /* 读取当前转子角度作为零位偏移 */
    Init_Input.V_Component1 = 0.0f;
    zero_electric_angle = electricalAngle(AS5047P_GetAngle(), POLE_PAIR);

    /* 恢复输出 */
    SVPWMsetPhaseVoltage(Init_Input, 1.5f * M_PI);
    
    DFOC_alignSensor_flag = 1;  /* 校准完成 */
}

/* ==========================================================================
 * PWM占空比设置
 * ========================================================================== */
void setPwm(float Ua, float Ub, float Uc)
{
    /* 电压限幅 */
    Ua = _constrain(Ua, 0.0f, voltage_power_supply);
    Ub = _constrain(Ub, 0.0f, voltage_power_supply);
    Uc = _constrain(Uc, 0.0f, voltage_power_supply);

    /* 电压转占空比 */
    float dc_a = _constrain(Ua / voltage_power_supply, 0.0f, 1.0f);
    float dc_b = _constrain(Ub / voltage_power_supply, 0.0f, 1.0f);
    float dc_c = _constrain(Uc / voltage_power_supply, 0.0f, 1.0f);

    /* 写入PWM比较寄存器 */
    TIM1->CCR1 = (uint32_t)roundf(dc_a * (PWM_PERIOD + 1));
    TIM1->CCR2 = (uint32_t)roundf(dc_b * (PWM_PERIOD + 1));
    TIM1->CCR3 = (uint32_t)roundf(dc_c * (PWM_PERIOD + 1));
}

/* ==========================================================================
 * 运放偏置电压校准
 * ========================================================================== */
void calibrateOffsets(void)
{
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 1000);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 1000);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 1000);
}

/* ==========================================================================
 * SPWM电压输出
 * ========================================================================== */
void SPWMsetPhaseVoltage(V_Component2 Ipark_Input, float angle_el)
{
    V_Component2 tmp2;
    V_Component3 tmp3;
    tmp2 = Ipark(Ipark_Input, angle_el);
    tmp3 = Iclerk(tmp2);
    setPwm(tmp3.V_Component1, tmp3.V_Component2, tmp3.V_Component3);
}

/* ==========================================================================
 * SVPWM电压输出
 * ========================================================================== */
void SVPWMsetPhaseVoltage(V_Component2 Ipark_Input, float angle_el)
{
    V_Component2 tmp2;
    tmp2 = Ipark(Ipark_Input, angle_el);
    SVPWM_3ShuntCalcDutyCycles(tmp2);
}

/* ==========================================================================
 * 电角度计算
 * ========================================================================== */
float electricalAngle(float shaft_angle, uint8_t pole_pairs)
{
    return DIR * shaft_angle * pole_pairs - zero_electric_angle;
}

/* ==========================================================================
 * 速度开环控制
 * ========================================================================== */
void velocityopenloop(float target_velocity, V_Component2 Ipark_Input)
{
    static float shaft_angle = 0.0f;
    target_velocity = target_velocity * M_PI * 2.0f;
    shaft_angle = _normalizeAngle(shaft_angle + target_velocity * Ts_Tim1);
    SVPWMsetPhaseVoltage(Ipark_Input, electricalAngle(shaft_angle, POLE_PAIR));
}

/* ==========================================================================
 * 扭矩闭环控制
 * ========================================================================== */
void torquecloseloop(V_Component2 Ipark_Input, float angle_filter)
{
    SVPWMsetPhaseVoltage(Ipark_Input, electricalAngle(angle_filter, POLE_PAIR));
}

/* ==========================================================================
 * 位置闭环控制1：位置→扭矩
 * ========================================================================== */
void anglecloseloop1(float angle_close, float angle_filter)
{
    contorller_Vout = PID_operator(angle_close - angle_filter, &pid_anglcontroller);
    V_Component2 Ipark_Input;
    Ipark_Input.V_Component1 = contorller_Vout;
    Ipark_Input.V_Component2 = 0.0f;
    torquecloseloop(Ipark_Input, angle_filter);
}

/* ==========================================================================
 * 位置闭环控制2：位置→速度→扭矩
 * ========================================================================== */
void anglecloseloop2(float angle_filter)
{
    velocity_close = contorller_Aout;
    velocitycloseloop2(angle_filter);
}

/* ==========================================================================
 * 速度计算（带滑动滤波）
 * ========================================================================== */
float velocity_solve(float angle, float Time_velo)
{
    uint16_t i;
    static float angle_prev = 0.0f;
    static float velocity = 0.0f;

    velocity = (angle - angle_prev) / Time_velo;
    velocity = LowPassFilter_Operator(velocity, &LowPass_velocity);

    /* 存入滑动缓存区 */
    hSpeed_Buffer[bSpeed_Buffer_Index] = velocity;
    bSpeed_Buffer_Index++;
    if (bSpeed_Buffer_Index == SPEED_BUFFER_SIZE)
    {
        bSpeed_Buffer_Index = 0;
    }

    /* 滑动平均 */
    velocity = 0.0f;
    for (i = 0; i < SPEED_BUFFER_SIZE; i++)
    {
        velocity += hSpeed_Buffer[i];
    }
    velocity /= SPEED_BUFFER_SIZE;

    angle_prev = angle;
    return velocity;
}

/* ==========================================================================
 * 速度计算2（带滑动滤波，大窗口）
 * ========================================================================== */
LowPassFilter_para LowPass_velocity1 = {0.75f, 0.0f};

float velocity_solve1(float angle, float Time_velo)
{
    uint16_t i;
    static float angle_prev = 0.0f;
    static float velocity = 0.0f;

    velocity = (angle - angle_prev) / Time_velo;
    velocity = LowPassFilter_Operator(velocity, &LowPass_velocity1);

    /* 存入滑动缓存区 */
    Speed_Buffer[Speed_Buffer_Index] = velocity;
    Speed_Buffer_Index++;
    if (Speed_Buffer_Index == SPEED_BUFFER_SIZE1)
    {
        Speed_Buffer_Index = 0;
    }

    /* 滑动平均 */
    velocity = 0.0f;
    for (i = 0; i < SPEED_BUFFER_SIZE1; i++)
    {
        velocity += Speed_Buffer[i];
    }
    velocity /= SPEED_BUFFER_SIZE1;

    angle_prev = angle;
    return velocity;
}

/* ==========================================================================
 * 速度闭环控制1（速度→扭矩）
 * ========================================================================== */
void velocitycloseloop(float angle_filter)
{
    V_Component2 Ipark_Input;
    Ipark_Input.V_Component1 = contorller_Vout;
    Ipark_Input.V_Component2 = 0.0f;
    torquecloseloop(Ipark_Input, angle_filter);
}

/* ==========================================================================
 * 速度闭环控制2（速度→电流→扭矩）
 * ========================================================================== */
void velocitycloseloop2(float angle_filter)
{
    V_Component2 Ipark_Input;
    cal_Iq_Id(angle_filter);
    PID_current_closeSet();

    Ipark_Input.V_Component1 = contorller_Vout;
    Ipark_Input.V_Component2 = 0.0f;
    torquecloseloop(Ipark_Input, angle_filter);
}

/* ==========================================================================
 * 速度环PID计算
 * ========================================================================== */
void PID_velocity_closeSet(void)
{
    contorller_Iout = PID_operator(velocity_close - hRot_Speed, &pid_velocontroller);
}

/* ==========================================================================
 * 电流环PID计算
 * ========================================================================== */
void PID_current_closeSet(void)
{
    contorller_Vout = PID_operator(contorller_Iout - hRot_current, &pid_currcontroller);
}

/* ==========================================================================
 * 位置环PID计算
 * ========================================================================== */
void PID_anglecloseloopSet(void)
{
    contorller_Aout = PID_operator(angle_close - h_angle, &pid_anglcontroller);
}