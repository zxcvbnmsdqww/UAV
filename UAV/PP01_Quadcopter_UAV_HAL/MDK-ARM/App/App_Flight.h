#ifndef __APP_FLIGHT_H__
#define __APP_FLIGHT_H__

#include "Inf_Motor.h"
#include "Com_Types.h"
#include "FreeRTOS.h"
#include "task.h"
#include "Inf_MPU6050.h"
#include "Com_Fliter.h"
#include "Com_IMU.h"
#include "Com_PID.h"

#define LIMIT(a, min, max) ((a) > (max) ? (max) : ((a) < (min) ? (min) : (a)))

void App_Flight_Set_Speed(Remote_Struct *remote_data, Flight_Status flight_status);
void App_Flight_Get_Gyro_Acc(Gyro_Acc_Struct *gyro_acc);
void App_Flight_Get_EulerAngle(Gyro_Acc_Struct *gyro_acc, EulerAngle_Struct *euler_angle, float dt);
void App_Flight_Calculate_PID(Gyro_Acc_Struct *gyro_acc, EulerAngle_Struct *euler_angle, Remote_Struct *remote_data, float dt);
void App_Flight_PID_Fix_Height(uint16_t height, uint16_t target_height, float dt);
#endif /* __APP_FLIGHT_H__ */
