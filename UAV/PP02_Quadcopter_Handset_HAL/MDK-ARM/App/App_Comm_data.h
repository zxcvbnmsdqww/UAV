#ifndef __APP_COMM_DATA_H__
#define __APP_COMM_DATA_H__

#include "Inf_SI24R1.h"
#include "Com_Types.h"

#define FRAME0 'Z'
#define FRAME1 'C'
#define FRAME2 'H'

void App_Send_Comm_Data(Remote_Struct *remote_status);

#endif /* __APP_COMM_DATA_H__ */
