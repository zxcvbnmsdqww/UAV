#include "Inf_Motor.h"

void Inf_Motor_Init(void)
{
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_4);
}
// 仅做测试使用
void Inf_Motor_Start(uint16_t pwm)
{
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, pwm);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, pwm);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pwm);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_4, pwm);
}

void Inf_Motor_Set_PWM(Motor_Struct *motor)
{
    __HAL_TIM_SET_COMPARE(motor->htim, motor->channel, motor->speed);
}
