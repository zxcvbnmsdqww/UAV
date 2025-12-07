#ifndef __INF_JOYSTICK_H__
#define __INF_JOYSTICK_H__

#include "adc.h"
#include "Com_Types.h"

void Inf_Joystick_Init(void);

void Inf_Joystick_Data_Process(Remote_Struct *remote_status);

#endif /* __INF_JOYSTICK_H__ */
