#include "App_Comm_data.h"

uint8_t tx_data_buff[TX_PLOAD_WIDTH] = {0};

void App_Send_Comm_Data(Remote_Struct *remote_data)
{
    // 帧头校验 3个字节
    // 待发送数据：THR 2个字节，YAW 2个字节，PIT 2个字节，ROL 2个字节，FIX 1个字节，SHUT 1个字节
    // 帧尾校验 4个字节
    // 总共需要17个字节
    tx_data_buff[0] = FRAME0; // 帧头校验1
    tx_data_buff[1] = FRAME1; // 帧头校验2
    tx_data_buff[2] = FRAME2; // 帧头校验3

    // 低位在前
    tx_data_buff[3] = remote_data->THR;       // 油门
    tx_data_buff[4] = remote_data->THR >> 8;  // 油门
    tx_data_buff[5] = remote_data->YAW;       // 偏航
    tx_data_buff[6] = remote_data->YAW >> 8;  // 偏航
    tx_data_buff[7] = remote_data->PIT;       // 俯仰
    tx_data_buff[8] = remote_data->PIT >> 8;  // 俯仰
    tx_data_buff[9] = remote_data->ROL;       // 横滚
    tx_data_buff[10] = remote_data->ROL >> 8; // 横滚

    taskENTER_CRITICAL();                       // 进入临界区
    tx_data_buff[11] = remote_data->FIX_HEIGHT; // 定高
    tx_data_buff[12] = remote_data->SHUT_DOWN;  // 关机

    // 发送完成后将定高、关机数据清零
    // 会涉及线程安全
    remote_data->FIX_HEIGHT = 0; // 定高
    remote_data->SHUT_DOWN = 0;  // 关机
    taskEXIT_CRITICAL();         // 退出临界区

    // 准确性检验
    uint32_t check_sum = 0;
    for (int i = 0; i < 13; i++)
    {
        check_sum += tx_data_buff[i];
    }

    // 低位在前
    tx_data_buff[13] = check_sum;       // 帧尾校验1
    tx_data_buff[14] = check_sum >> 8;  // 帧尾校验2
    tx_data_buff[15] = check_sum >> 16; // 帧尾校验3
    tx_data_buff[16] = check_sum >> 24; // 帧尾校验4

    Inf_SI24R1_TxPacket(tx_data_buff);
}
