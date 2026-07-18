#include "zf_common_headfile.h"
#include "Motor.h"

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     电机初始化，配置4路PWM（互补正反转控制，占空比0-10000对应0-100%）
// 参数说明     void
// 返回参数     void
// 使用示例     Motor_Init();
// 备注信息     PWMA三路(P11/P14/P13)共用同一频率，PWMB一路(P02)独立频率
//              全部初始化为 10kHz, 占空比0
//-------------------------------------------------------------------------------------------------------------------
void Motor_Init(void)
{
    // 右电机正转引脚 P02 -> PWMB_CH3
    pwm_init(MOTOR_RIGHT_P, MOTOR_PWM_FREQ, 0);

    // 右电机反转引脚 P11 -> PWMA_CH1N（与下面PWMA通道共用频率，freq参数以最后一次为准）
    pwm_init(MOTOR_RIGHT_N, MOTOR_PWM_FREQ, 0);

    // 左电机正转引脚 P14 -> PWMA_CH3P
    pwm_init(MOTOR_LEFT_P,  MOTOR_PWM_FREQ, 0);

    // 左电机反转引脚 P13 -> PWMA_CH2N
    pwm_init(MOTOR_LEFT_N,  MOTOR_PWM_FREQ, 0);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     右电机占空比设置（互补正反转）
// 参数说明     duty  占空比 -100 ~ +100
//                    正数(1~100)  = 正转: P02输出PWM, P11输出0
//                    负数(-1~-100)= 反转: P02输出0, P11输出PWM
//                    0            = 刹车: 两路均输出0
// 返回参数     void
// 使用示例     Motor_Right_Set(50);   // 右电机正转 50% 占空比
//              Motor_Right_Set(-80);  // 右电机反转 80% 占空比
//              Motor_Right_Set(0);    // 右电机制动
//-------------------------------------------------------------------------------------------------------------------
void Motor_Right_Set(int16 duty)
{
    uint32 abs_duty;

    if (duty > 0)
    {
        // 正转: P02 PWM, P11 = 0
        abs_duty = (uint32)duty * (PWM_DUTY_MAX / 100);
        pwm_set_duty(MOTOR_RIGHT_P, abs_duty);
        pwm_set_duty(MOTOR_RIGHT_N, 0);
    }
    else if (duty < 0)
    {
        // 反转: P02 = 0, P11 PWM
        abs_duty = (uint32)(-duty) * (PWM_DUTY_MAX / 100);
        pwm_set_duty(MOTOR_RIGHT_P, 0);
        pwm_set_duty(MOTOR_RIGHT_N, abs_duty);
    }
    else
    {
        // 刹车: 两路均输出0
        pwm_set_duty(MOTOR_RIGHT_P, 0);
        pwm_set_duty(MOTOR_RIGHT_N, 0);
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     左电机占空比设置（互补正反转）
// 参数说明     duty  占空比 -100 ~ +100
//                    正数(1~100)  = 正转: P14输出PWM, P13输出0
//                    负数(-1~-100)= 反转: P14输出0, P13输出PWM
//                    0            = 刹车: 两路均输出0
// 返回参数     void
// 使用示例     Motor_Left_Set(50);   // 左电机正转 50% 占空比
//              Motor_Left_Set(-80);  // 左电机反转 80% 占空比
//              Motor_Left_Set(0);    // 左电机制动
//-------------------------------------------------------------------------------------------------------------------
void Motor_Left_Set(int16 duty)
{
    uint32 abs_duty;

    if (duty > 0)
    {
        // 正转: P14 PWM, P13 = 0
        abs_duty = (uint32)duty * (PWM_DUTY_MAX / 100);
        pwm_set_duty(MOTOR_LEFT_P, abs_duty);
        pwm_set_duty(MOTOR_LEFT_N, 0);
    }
    else if (duty < 0)
    {
        // 反转: P14 = 0, P13 PWM
        abs_duty = (uint32)(-duty) * (PWM_DUTY_MAX / 100);
        pwm_set_duty(MOTOR_LEFT_P, 0);
        pwm_set_duty(MOTOR_LEFT_N, abs_duty);
    }
    else
    {
        // 刹车: 两路均输出0
        pwm_set_duty(MOTOR_LEFT_P, 0);
        pwm_set_duty(MOTOR_LEFT_N, 0);
    }
}