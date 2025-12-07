#include "FreeRTOS_Task.h"

// 定义LED灯
LED_Struct led_left_top = {LED1_GPIO_Port, LED1_Pin};
LED_Struct led_right_top = {LED2_GPIO_Port, LED2_Pin};
LED_Struct led_right_bottom = {LED3_GPIO_Port, LED3_Pin};
LED_Struct led_left_bottom = {LED4_GPIO_Port, LED4_Pin};

// 定义遥控状态
Remote_Status remote_status = DISCONNECTED;
// 定义遥控数据
Remote_Struct remote_data;
// 定义飞行状态
Flight_Status flight_status = IDLE;
// 定义油门状态
THR_Status thr_status = FREE;
// 定义陀螺仪+加速度
Gyro_Acc_Struct gyro_acc;
// 定义欧拉角
EulerAngle_Struct euler_angle;
// 定义高度，目标高度
uint16_t height = 0;
uint16_t target_height = 0;

// 创建电源任务
void power_task(void *pvParameters);
#define POWER_TASK_PRIORITY 3
#define POWER_TASK_STACK_SIZE 128
TaskHandle_t power_task_handle;
#define POWER_PERIOD 10000 // 10s

// 创建飞控任务
// 1.获取传感器数据
// 2.控制电机转速（通过定时器产生PWM）
void flight_task(void *pvParameters);
#define FLIGHT_TASK_PRIORITY 4
#define FLIGHT_TASK_STACK_SIZE 128
TaskHandle_t flight_task_handle;
#define FLIGHT_PWM 100  // 占空比100/1000
#define FLIGHT_PERIOD 6 // 6ms

// 创建灯控任务
void led_task(void *pvParameters);
#define LED_TASK_PRIORITY 3
#define LED_TASK_STACK_SIZE 128
TaskHandle_t led_task_handle;
#define LED_PERIOD 50 // 50ms

// 创建通讯任务
void comm_task(void *pvParameters);
#define COMM_TASK_PRIORITY 4
#define COMM_TASK_STACK_SIZE 128
TaskHandle_t comm_task_handle;
#define COMM_PERIOD 6 // 6ms

void FreeRTOS_Start(void)
{
    Inf_MPU6050_Init();
    Inf_Fix_Height_Init();
    // 创建电源任务
    xTaskCreate(power_task, "power_task", POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &power_task_handle);
    // 创建飞控任务
    xTaskCreate(flight_task, "motor_task", FLIGHT_TASK_STACK_SIZE, NULL, FLIGHT_TASK_PRIORITY, &flight_task_handle);
    // 创建灯控任务
    xTaskCreate(led_task, "led_task", LED_TASK_STACK_SIZE, NULL, LED_TASK_PRIORITY, &led_task_handle);
    // 创建通讯任务
    xTaskCreate(comm_task, "comm_task", COMM_TASK_STACK_SIZE, NULL, COMM_TASK_PRIORITY, &comm_task_handle);
    // 启动调度器
    vTaskStartScheduler();
}

void power_task(void *pvParameters)
{
    uint32_t tick_count = xTaskGetTickCount();
    while (1)
    {
        // 采用任务通知的方式
        //  默认为0，任务通知后变为1
        uint32_t notify_result = ulTaskNotifyTake(pdTRUE, POWER_PERIOD);
        if (notify_result == 0)
        {
            // 开机
            Inf_Power_Start();
        }
        else
        {
            // 关闭电源
            Inf_Power_Stop();
        }
    }
}

void flight_task(void *pvParameters)
{
    Inf_Motor_Init();
    uint32_t tick_count = xTaskGetTickCount();
    while (1)
    {
        // 获取MPU6050数据
        App_Flight_Get_Gyro_Acc(&gyro_acc);

        // 根据六轴数据——四元数计算——获得欧拉角
        App_Flight_Get_EulerAngle(&gyro_acc, &euler_angle, FLIGHT_PERIOD / 1000.0f);

        // 计算PID
        App_Flight_Calculate_PID(&gyro_acc, &euler_angle, &remote_data, FLIGHT_PERIOD / 1000.0f);

        // 获取高度
        Inf_Fix_Height_Get_Distance(&height);
        // 设计PID定高
        App_Flight_PID_Fix_Height(height, target_height, FLIGHT_PERIOD / 1000.0f);
        // 根据状态控制电机转速
        App_Flight_Set_Speed(&remote_data, flight_status);
        vTaskDelayUntil(&tick_count, FLIGHT_PERIOD);
    }
}

void led_task(void *pvParameters)
{
    uint32_t tick_count = xTaskGetTickCount();
    while (1)
    {
        /*当前运行的代码逻辑*/
        // 判断遥控状态->控制前两个灯
        switch (remote_status)
        {
        case DISCONNECTED: // 常灭
            Inf_LED_Turn_Off(&led_left_top);
            Inf_LED_Turn_Off(&led_right_top);
            break;
        case CONNECTED: // 常亮
            Inf_LED_Turn_On(&led_left_top);
            Inf_LED_Turn_On(&led_right_top);
            break;
        default:
            break;
        }

        // 判断飞行状态->控制后两个灯
        switch (flight_status)
        {
        case IDLE: // 慢闪
            Inf_LED_Blink(&led_right_bottom, 500);
            Inf_LED_Blink(&led_left_bottom, 500);
            break;
        case FLYING: // 快闪
            Inf_LED_Blink(&led_right_bottom, 50);
            Inf_LED_Blink(&led_left_bottom, 50);
            break;
        case FIX_HIGHT: // 常亮
            Inf_LED_Turn_On(&led_right_bottom);
            Inf_LED_Turn_On(&led_left_bottom);
            break;
        case FAULE: // 常灭
            Inf_LED_Turn_Off(&led_right_bottom);
            Inf_LED_Turn_Off(&led_left_bottom);
            break;
        default:
            break;
        }

        vTaskDelayUntil(&tick_count, LED_PERIOD);
    }
}

// 无人机进入接收模式
void comm_task(void *pvParameters)
{
    Inf_SI24R1_Init();
    uint32_t tick_count = xTaskGetTickCount();
    while (1)
    {
        Comm_status isReceived = App_Comm_Rx_Data(&remote_data);

        // 处理连接状态
        App_Comm_Rx_Handle_Connect(isReceived, &remote_status);

        // 处理关机状态
        if (isReceived == COM_OK)
        {
            if (remote_data.SHUT_DOWN == 1)
            {
                // 发送任务通知
                xTaskNotifyGive(power_task_handle);
            }
        }

        // 处理飞行状态
        App_Comm_Rx_Handle_Flight(remote_status, &remote_data, &flight_status, &thr_status);
        vTaskDelayUntil(&tick_count, COMM_PERIOD);
    }
}
