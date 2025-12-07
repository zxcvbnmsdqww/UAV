#include "Inf_LED.h"

void Inf_LED_Turn_On(LED_Struct *led)
{
    HAL_GPIO_WritePin(led->port, led->pin, GPIO_PIN_RESET);
}

void Inf_LED_Turn_Off(LED_Struct *led)
{
    HAL_GPIO_WritePin(led->port, led->pin, GPIO_PIN_SET);
}

void Inf_LED_Blink(LED_Struct *led, uint16_t period)
{
    TickType_t current_tick = xTaskGetTickCount();
    if (current_tick - led->last_tick >= period)
    {
        HAL_GPIO_TogglePin(led->port, led->pin);
        led->last_tick = current_tick;
    }
}
