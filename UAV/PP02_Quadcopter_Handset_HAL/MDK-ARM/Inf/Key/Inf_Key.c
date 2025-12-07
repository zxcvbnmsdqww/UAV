#include "Inf_Key.h"

KEY_TYPE Inf_Key_Scan(void)
{
    if (READ_KEY_LEFT_X == GPIO_PIN_RESET)
    {
        uint32_t start = xTaskGetTickCount();
        vTaskDelay(10); // 消抖
        if (READ_KEY_LEFT_X == GPIO_PIN_RESET)
        {
            while (READ_KEY_LEFT_X == GPIO_PIN_RESET)
                ; // 等待松开
            uint32_t stop = xTaskGetTickCount();
            if (stop - start > 500)
            {
                return KEY_LEFT_X_LONG;
            }
            return KEY_LEFT_X;
        }
    }
    else if (READ_KEY_RIGHT_X == GPIO_PIN_RESET)
    {
        uint32_t start = xTaskGetTickCount();
        vTaskDelay(10); // 消抖
        if (READ_KEY_RIGHT_X == GPIO_PIN_RESET)
        {
            while (READ_KEY_RIGHT_X == GPIO_PIN_RESET)
                ; // 等待松开
            uint32_t stop = xTaskGetTickCount();
            if (stop - start > 500)
            {
                return KEY_RIGHT_X_LONG;//长按启动校准
            }
            return KEY_RIGHT_X;
        }
    }
    else if (READ_KEY_UP == GPIO_PIN_RESET)
    {
        vTaskDelay(10); // 消抖
        if (READ_KEY_UP == GPIO_PIN_RESET)
        {
            while (READ_KEY_UP == GPIO_PIN_RESET)
                ; // 等待松开
            return KEY_UP;
        }
    }
    else if (READ_KEY_DOWN == GPIO_PIN_RESET)
    {
        vTaskDelay(10); // 消抖
        if (READ_KEY_DOWN == GPIO_PIN_RESET)
        {
            while (READ_KEY_DOWN == GPIO_PIN_RESET)
                ; // 等待松开
            return KEY_DOWN;
        }
    }
    else if (READ_KEY_LEFT == GPIO_PIN_RESET)
    {
        vTaskDelay(10); // 消抖
        if (READ_KEY_LEFT == GPIO_PIN_RESET)
        {
            while (READ_KEY_LEFT == GPIO_PIN_RESET)
                ; // 等待松开
            return KEY_LEFT;
        }
    }
    else if (READ_KEY_RIGHT == GPIO_PIN_RESET)
    {
        vTaskDelay(10); // 消抖
        if (READ_KEY_RIGHT == GPIO_PIN_RESET)
        {
            while (READ_KEY_RIGHT == GPIO_PIN_RESET)
                ; // 等待松开
            return KEY_RIGHT;
        }
    }
    return KEY_NULL;
}
