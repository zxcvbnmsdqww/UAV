#include "App_Process_Key_data.h"

extern int joystick_basic_data[4]; // 声明外部变量

void App_Process_Key_Data(Remote_Struct *remote_status)
{
    KEY_TYPE key = Inf_Key_Scan();
    switch (key)
    {
    case KEY_LEFT_X:
        debug_printfln("KEY_LEFT_X");
        remote_status->SHUT_DOWN = SET; // 为1时关机
        break;
    case KEY_RIGHT_X:
        debug_printfln("KEY_RIGHT_X");
        remote_status->FIX_HEIGHT = SET; // 为1时固定高度
        break;
    case KEY_UP:
        debug_printfln("KEY_UP");
        joystick_basic_data[2] -= 10; 
        break;
    case KEY_DOWN:
        debug_printfln("KEY_DOWN");
        joystick_basic_data[2] += 10;
        break;
    case KEY_LEFT:
        debug_printfln("KEY_LEFT");
        joystick_basic_data[3] += 10;
        break;
    case KEY_RIGHT:
        debug_printfln("KEY_RIGHT");
        joystick_basic_data[3] -= 10;
        break;
    case KEY_LEFT_X_LONG:
        debug_printfln("KEY_LEFT_X_LONG");
        break;
    case KEY_RIGHT_X_LONG:
        debug_printfln("KEY_RIGHT_X_LONG");
        // todo:校准
        App_Joystick_Calibration(remote_status);
        break;
    default:
        break;
    }
}
