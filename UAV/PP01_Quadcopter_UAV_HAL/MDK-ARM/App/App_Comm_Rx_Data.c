#include "App_Comm_Rx_Data.h"

uint8_t rx_data_buff[TX_PLOAD_WIDTH] = {0};
extern uint16_t target_height;
extern uint16_t height;
extern float static_acc_z;

Comm_status App_Comm_Rx_Data(Remote_Struct *remote)
{
    // 读取遥控数据
    uint8_t is_received = Inf_SI24R1_RxPacket(rx_data_buff);

    // 检查遥控数据是否有效
    if (is_received != 0)
    {
        return COM_ERROR;
    }
    // 检查帧头 3个字节
    if (rx_data_buff[0] != FRAME0 || rx_data_buff[1] != FRAME1 || rx_data_buff[2] != FRAME2)
    {
        return COM_ERROR;
    }
    // 检查帧尾
    uint32_t check_sum = 0;
    uint32_t receive_sum = 0;
    for (int i = 0; i < 13; i++)
    {
        check_sum += rx_data_buff[i];
    }
    receive_sum = rx_data_buff[13] | (rx_data_buff[14] << 8) | (rx_data_buff[15] << 16) | (rx_data_buff[16] << 24);
    if (check_sum != receive_sum)
    {
        return COM_ERROR;
    }
    // 解析数据
    remote->THR = rx_data_buff[3] | (rx_data_buff[4] << 8);  // 油门
    remote->YAW = rx_data_buff[5] | (rx_data_buff[6] << 8);  // 偏航
    remote->PIT = rx_data_buff[7] | (rx_data_buff[8] << 8);  // 俯仰
    remote->ROL = rx_data_buff[9] | (rx_data_buff[10] << 8); // 横滚
    remote->FIX_HEIGHT = rx_data_buff[11];                   // 定高
    remote->SHUT_DOWN = rx_data_buff[12];                    // 关机
    return COM_OK;
}

// uint8_t count = 0;
uint32_t last_tick = 0;
uint32_t max_duration_tick = 0;
uint32_t min_duration_tick = 0;

void App_Comm_Rx_Handle_Connect(Comm_status isReceived, Remote_Status *remote_status)
{
    // 接收到1次数据就连接成功，超过100次未接收到连接失败
    /*
        if (isReceived == COM_OK)
        {
            *remote_status = CONNECTED;
            count = 0;
        }
        else if (isReceived == COM_ERROR)
        {
            count++;
            if (count > 100)
            {
                count = 100;
                *remote_status = DISCONNECTED;
            }
        }
    */
    // 第二种写法
    if (isReceived == COM_OK)
    {
        *remote_status = CONNECTED;
        last_tick = xTaskGetTickCount();
    }
    else
    {
        if (xTaskGetTickCount() - last_tick > 600)
        {
            *remote_status = DISCONNECTED;
        }
    }
}
// 判断是否解锁
Comm_status App_Comm_Unlock(Remote_Struct *remote_data, THR_Status *thr_status)
{
    switch (*thr_status)
    {
    case FREE: // 空闲
        /* code */
        if (remote_data->THR >= 900) // 油门摇杆拉到最大
        {
            *thr_status = MAX; //
            max_duration_tick = xTaskGetTickCount();
        }
        break;
    case MAX: // 拉到最大
        /* code */
        if (remote_data->THR < 900) // 油门摇杆拉到最小
        {
            if (xTaskGetTickCount() - max_duration_tick > 1000) // 超过1s
            {
                *thr_status = LEAVE_MAX;
            }
            else
            {
                *thr_status = FREE; //
            }
        }
        break;
    case LEAVE_MAX: // 离开最大
        if (remote_data->THR <= 100)
        {
            *thr_status = MIN;
            min_duration_tick = xTaskGetTickCount();
        }
        break;
    case MIN:                                                // 拉到最小
        if (xTaskGetTickCount() - min_duration_tick <= 1000) // 油门摇杆拉到最大
        {
            if (remote_data->THR > 100)
            {
                *thr_status = FREE;
            }
            else
            {
                *thr_status = UNLOCK;
            }
        }
        break;
    }
    if (*thr_status == UNLOCK) // 解锁成功
    {
        return COM_OK;
    }
    return COM_ERROR;
}

void App_Comm_Rx_Handle_Flight(Remote_Status remote_status, Remote_Struct *remote_data, Flight_Status *flight_status, THR_Status *thr_status)
{
    switch (*flight_status)
    {
    case IDLE: // 空闲:
        /* code */
        if (remote_status == CONNECTED) // 连接成功
        {
            // 判断是否开锁->油门摇杆先拉到最大，然后拉到最小
            if (App_Comm_Unlock(remote_data, thr_status) == COM_OK) // 开锁成功
            {
                *flight_status = FLYING; // 飞行
                static_acc_z = Com_IMU_GetNormAccZ();
            }
        }
        break;
    case FLYING: // 飞行:
        /* code */
        if (remote_status == CONNECTED) // 连接成功
        {
            if (remote_data->FIX_HEIGHT == 1) // 定高
            {
                *flight_status = FIX_HIGHT; // 定高
                target_height = height;
            }
            else
            {
                *flight_status = FAULE; // 故障
            }
        }
        break;
    case FIX_HIGHT: // 定高:
        /* code */
        if (remote_status == CONNECTED) // 连接成功
        {
            if (remote_data->FIX_HEIGHT == 1) // 取消定高
            {
                *flight_status = FLYING; // 飞行
            }
            else
            {
                *flight_status = FAULE; // 故障
            }
        }
        break;
    case FAULE: // 故障:
        // 等待降落
        // TODO: 等待任务通知
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        // 最终进入加锁的空闲状态
        *flight_status = IDLE; // 空闲
        *thr_status = FREE;    // 空闲
        break;
    }
}
