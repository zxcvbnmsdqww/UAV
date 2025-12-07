#ifndef __APP_COMM_RX_DATA_H__
#define __APP_COMM_RX_DATA_H__

#include "Inf_SI24R1.h"
#include "Com_Types.h"
#include "Com_IMU.h"
#define FRAME0 'Z'
#define FRAME1 'C'
#define FRAME2 'H'

Comm_status App_Comm_Rx_Data(Remote_Struct *remote);
void App_Comm_Rx_Handle_Connect(Comm_status isReceived, Remote_Status *remote_status);
void App_Comm_Rx_Handle_Flight(Remote_Status remote_status, Remote_Struct *remote_data, Flight_Status *flight_status, THR_Status *thr_status);

#endif /* __APP_COMM_RX_DATA_H__ */
