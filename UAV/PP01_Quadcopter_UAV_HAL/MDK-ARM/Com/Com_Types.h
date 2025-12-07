#ifndef __COM_TYPES_H__
#define __COM_TYPES_H__

#include "gpio.h"

// 自检状态
typedef enum
{
    COM_OK = 0,
    COM_ERROR,
} Comm_status;

// 电机结构体
typedef struct
{
    /* data */
    TIM_HandleTypeDef *htim;
    uint32_t channel;
    int16_t speed; // 电机转速;
} Motor_Struct;

// LED结构体
typedef struct
{
    /* data */
    GPIO_TypeDef *port;
    uint16_t pin;
    uint32_t last_tick;
} LED_Struct;

// 遥控状态
typedef enum
{
    DISCONNECTED = 0, /*未连接*/
    CONNECTED,        /*已连接*/
} Remote_Status;

// 飞行状态
typedef enum
{
    IDLE = 0,  /*空闲*/
    FLYING,    /*飞行*/
    FIX_HIGHT, /*定高飞行*/
    FAULE,     /*故障*/
} Flight_Status;

// 遥控数据
typedef struct
{
    int16_t THR;        // 油门
    int16_t YAW;        // 偏航
    int16_t PIT;        // 俯仰   前后
    int16_t ROL;        // 横滚   左右
    uint8_t FIX_HEIGHT; // 定高
    uint8_t SHUT_DOWN;  // 关机
} Remote_Struct;

// 遥控状态
typedef enum
{
    FREE,
    MAX,
    LEAVE_MAX,
    MIN,
    UNLOCK,
} THR_Status;

// 陀螺仪
typedef struct
{
    int16_t x;
    int16_t y;
    int16_t z;
} Gyro_Struct;

// 加速度
typedef struct
{
    int16_t x;
    int16_t y;
    int16_t z;
} Acc_Struct;

// 陀螺仪+加速度
typedef struct
{
    Gyro_Struct gyro;
    Acc_Struct acc;
} Gyro_Acc_Struct;

// 欧拉角
typedef struct
{
    float pitch;
    float roll;
    float yaw;
} EulerAngle_Struct;

// PID参数
typedef struct
{
    float kp;         // 比例增益  恢复是否及时  过大会震荡 过小恢复慢
    float ki;         // 积分增益  消除稳态误差
    float kd;         // 微分增益  消除过调
    float desire;     // 目标值
    float measure;    // 测量值
    float integral;   // 误差积分
    float last_error; // 上一次的误差
    float output;
} PID_Struct;

#endif /* __COM_TYPES_H__ */
