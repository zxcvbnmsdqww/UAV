#ifndef __FREERTOS_TASK_H__
#define __FREERTOS_TASK_H__

#include "FreeRTOS.h"
#include "task.h"
#include "Com_Debug.h"
#include "main.h"
#include "Inf_Power.h"
#include "Inf_SI24R1.h"
#include "App_Process_Key_data.h"
#include "App_Process_Joystick_data.h"
#include "App_Comm_data.h"
#include "App_Display.h"

void FreeRTOS_Start(void);

#endif /* __FREERTOS_TASK_H__ */
