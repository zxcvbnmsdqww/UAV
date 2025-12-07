#include "Inf_Joystick.h"

uint16_t joystick_value[4] = {0};

void Inf_Joystick_Init(void)
{
    // ³õÊ¼»¯ADC
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)joystick_value, 4);
}

void Inf_Joystick_Data_Process(Remote_Struct *remote_status)
{
    // 0ÓÍÃÅ 1Æ«º½ 2¸©Ñö 3¹ö¶¯
    remote_status->THR = joystick_value[0];
    remote_status->YAW = joystick_value[1];
    remote_status->PIT = joystick_value[2];
    remote_status->ROL = joystick_value[3];
}
