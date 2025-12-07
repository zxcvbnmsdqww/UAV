#ifndef __APP_PROCESS_JOYSTICK_DATA_H__
#define __APP_PROCESS_JOYSTICK_DATA_H__

#include "Inf_Joystick.h"
#include "Inf_Key.h"
#define LIMIT(x, min, max) ((x) < (min) ? (min) : ((x) > (max) ? (max) : (x)))

void App_Process_Joystick_Data(Remote_Struct *remote_status);
void App_Joystick_Calibration(Remote_Struct *remote_status);

#endif /* __APP_PROCESS_JOYSTICK_DATA_H__ */
