#include "Inf_Power.h"

void Inf_Power_Start(void)
{
    // 定时启动电源，
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_RESET); // 打开电源
    vTaskDelay(80);                                                        // 等待80ms
    HAL_GPIO_WritePin(POWER_KEY_GPIO_Port, POWER_KEY_Pin, GPIO_PIN_SET);   // 关闭电源
}
