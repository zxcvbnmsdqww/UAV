#ifndef __INF_MOTOR_H__
#define __INF_MOTOR_H__

#include "tim.h"
#include "Com_Types.h"

void Inf_Motor_Init(void);
void Inf_Motor_Start(uint16_t pwm);
void Inf_Motor_Set_PWM(Motor_Struct *motor);

#endif /* __INF_MOTOR_H__ */
