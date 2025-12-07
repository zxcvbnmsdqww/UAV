#include "App_Process_Joystick_data.h"
#define CALIBRATION_THRESHOLD 50 // 校准阈值
// 计算偏移量的平均值
int16_t joystick_basic_data[4] = {0};

/**
 * 通过计算偏移量的累加和，再减去平均值，进行校准
 */
void App_Joystick_Calibration(Remote_Struct *remote_status)
{
    int16_t sum_offset[4] = {0};
    for (int i = 0; i < CALIBRATION_THRESHOLD; i++) // 采集50次
    {
        sum_offset[0] += remote_status->THR - 0;   // 油门
        sum_offset[1] += remote_status->YAW - 500; // 偏航
        sum_offset[2] += remote_status->PIT - 500; // 俯仰
        sum_offset[3] += remote_status->ROL - 500; // 横滚
        vTaskDelay(10);
    }
    joystick_basic_data[0] += sum_offset[0] / CALIBRATION_THRESHOLD; // 油门
    joystick_basic_data[1] += sum_offset[1] / CALIBRATION_THRESHOLD; // 偏航
    joystick_basic_data[2] += sum_offset[2] / CALIBRATION_THRESHOLD; // 俯仰
    joystick_basic_data[3] += sum_offset[3] / CALIBRATION_THRESHOLD; // 横滚
}

void App_Process_Joystick_Data(Remote_Struct *remote_status)
{
    // 进入临界区
    taskENTER_CRITICAL();
    Inf_Joystick_Data_Process(remote_status);
    // 确定范围和极性 0~1000
    remote_status->THR = 1000 - remote_status->THR * 1000 / 4095; // 油门
    remote_status->YAW = 1000 - remote_status->YAW * 1000 / 4095; // 偏航
    remote_status->PIT = 1000 - remote_status->PIT * 1000 / 4095; // 俯仰
    remote_status->ROL = 1000 - remote_status->ROL * 1000 / 4095; // 横滚
    // 修正偏移量
    remote_status->THR -= joystick_basic_data[0]; // 油门
    remote_status->YAW -= joystick_basic_data[1]; // 偏航
    remote_status->PIT -= joystick_basic_data[2]; // 俯仰
    remote_status->ROL -= joystick_basic_data[3]; // 横滚
    // 限定范围
    remote_status->THR = LIMIT(remote_status->THR, 0, 1000); // 油门
    remote_status->YAW = LIMIT(remote_status->YAW, 0, 1000); // 偏航
    remote_status->PIT = LIMIT(remote_status->PIT, 0, 1000); // 俯仰
    remote_status->ROL = LIMIT(remote_status->ROL, 0, 1000); // 横滚
    // 退出临界区
    taskEXIT_CRITICAL();
}
