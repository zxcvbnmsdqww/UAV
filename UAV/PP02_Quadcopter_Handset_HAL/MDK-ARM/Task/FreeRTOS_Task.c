#include "FreeRTOS_Task.h"

Remote_Struct remote_data;

// 创建电源任务
void power_task(void *pvParameters);
#define POWER_TASK_PRIORITY 3
#define POWER_TASK_STACK_SIZE 128
TaskHandle_t power_task_handle;
#define POWER_PERIOD 10000 // 10s

// 创建通讯任务
void comm_task(void *pvParameters);
#define COMM_TASK_PRIORITY 4
#define COMM_TASK_STACK_SIZE 128
TaskHandle_t comm_task_handle;
#define COMM_PERIOD 6 // 6ms

// 创建按键任务
void key_task(void *pvParameters);
#define KEY_TASK_PRIORITY 4
#define KEY_TASK_STACK_SIZE 128
TaskHandle_t key_task_handle;
#define KEY_PERIOD 10 // 10ms

// 创建摇杆任务
void joystick_task(void *pvParameters);
#define JOYSTICK_TASK_PRIORITY 4
#define JOYSTICK_TASK_STACK_SIZE 128
TaskHandle_t joystick_task_handle;
#define JOYSTICK_PERIOD 10 // 10ms

// 创建显示任务
void display_task(void *pvParameters);
#define DISPLAY_TASK_PRIORITY 2
#define DISPLAY_TASK_STACK_SIZE 128
TaskHandle_t display_task_handle;
#define DISPLAY_PERIOD 10 // 10ms

void FreeRTOS_Start(void)
{
    // 创建电源任务
    xTaskCreate(power_task, "power_task", POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &power_task_handle);
    // 创建通讯任务
    xTaskCreate(comm_task, "comm_task", COMM_TASK_STACK_SIZE, NULL, COMM_TASK_PRIORITY, &comm_task_handle);
    // 创建按键任务
    xTaskCreate(key_task, "key_task", KEY_TASK_STACK_SIZE, NULL, KEY_TASK_PRIORITY, &key_task_handle);
    // 创建摇杆任务
    xTaskCreate(joystick_task, "joystick_task", JOYSTICK_TASK_STACK_SIZE, NULL, JOYSTICK_TASK_PRIORITY, &joystick_task_handle);
    // 创建显示任务
    xTaskCreate(display_task, "display_task", DISPLAY_TASK_STACK_SIZE, NULL, DISPLAY_TASK_PRIORITY, &display_task_handle);
    // 启动调度器
    vTaskStartScheduler();
}

void power_task(void *pvParameters)
{
    uint32_t tick_count = xTaskGetTickCount();
    while (1)
    {
        // 每10s启动一次电源
        vTaskDelayUntil(&tick_count, POWER_PERIOD);
        Inf_Power_Start();
    }
}

// 无人机进入接收模式
void comm_task(void *pvParameters)
{
    Inf_SI24R1_Init();
    uint32_t tick_count = xTaskGetTickCount();
    while (1)
    {
        App_Send_Comm_Data(&remote_data);
        vTaskDelayUntil(&tick_count, COMM_PERIOD);
    }
}

// 按键任务
void key_task(void *pvParameters)
{
    uint32_t tick_count = xTaskGetTickCount();
    while (1)
    {
        App_Process_Key_Data(&remote_data);
        vTaskDelayUntil(&tick_count, KEY_PERIOD);
    }
}

// 摇杆任务
void joystick_task(void *pvParameters)
{
    uint32_t tick_count = xTaskGetTickCount();
    while (1)
    {
        App_Process_Joystick_Data(&remote_data);
        vTaskDelayUntil(&tick_count, JOYSTICK_PERIOD);
    }
}

// 显示任务
void display_task(void *pvParameters)
{
    App_Display_Start();
    TickType_t tick_count = xTaskGetTickCount();
    while (1)
    {
        App_Display_Show();
        vTaskDelayUntil(&tick_count, DISPLAY_PERIOD);
    }
}
