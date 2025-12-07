#include "Com_Debug.h"

void Debug_Init(void)
{
    //MX_USART2_UART_Init();
}


int fputc(int c, FILE *file)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&c, 1, 1000);
    return c;
}

