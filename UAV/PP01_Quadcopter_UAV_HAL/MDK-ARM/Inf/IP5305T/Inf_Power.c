#include "Inf_Power.h"

static void Inf_Power_Pressed(void)
{
    // 定时启动电源，
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_RESET); // 打开电源
    vTaskDelay(80);                                                        // 等待80ms
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_SET);   // 关闭电源
}

void Inf_Power_Start(void)
{
    // 开机
    Inf_Power_Pressed();
}

// 1秒内按两次按键进行关机
void Inf_Power_Stop(void)
{
    // 关闭电源
    Inf_Power_Pressed();
    vTaskDelay(300);
    Inf_Power_Pressed();
}
