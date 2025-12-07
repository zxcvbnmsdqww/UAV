#ifndef __COM_TYPES_H__
#define __COM_TYPES_H__

#include "gpio.h"

// 自检状态
typedef enum
{
    COM_OK = 0,
    COM_ERROR,
} Comm_status;

// 按键类型
typedef enum
{
    KEY_NULL = 0,
    KEY_LEFT_X,
    KEY_RIGHT_X,
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_LEFT_X_LONG,
    KEY_RIGHT_X_LONG,
} KEY_TYPE;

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

#endif /* __COM_TYPES_H__ */
