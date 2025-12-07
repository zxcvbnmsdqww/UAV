#include "App_Flight.h"

extern TaskHandle_t comm_task_handle;
// 定义四个轴电机
Motor_Struct motor_left_top = {&htim3, TIM_CHANNEL_1, 0};
Motor_Struct motor_right_top = {&htim2, TIM_CHANNEL_2, 0};
Motor_Struct motor_right_bottom = {&htim1, TIM_CHANNEL_3, 0};
Motor_Struct motor_left_bottom = {&htim4, TIM_CHANNEL_4, 0};

// 定义PID参数——俯仰角、横滚角、偏航角
PID_Struct pid_pitch = {.kp = 0.0f, .ki = 0.0f, .kd = 0.0f};
PID_Struct pid_gyro_y = {.kp = 0.0f, .ki = 0.0f, .kd = 0.0f};

PID_Struct pid_roll = {.kp = 0.0f, .ki = 0.0f, .kd = 0.0f};
PID_Struct pid_gyro_x = {.kp = 0.0f, .ki = 0.0f, .kd = 0.0f};

PID_Struct pid_yaw = {.kp = 0.0f, .ki = 0.0f, .kd = 0.0f};
PID_Struct pid_gyro_z = {.kp = 0.0f, .ki = 0.0f, .kd = 0.0f};

// 定义PID参数——高度 外环高度，内环z轴速度
PID_Struct pid_height = {.kp = 0.0f, .ki = 0.0f, .kd = 0.0f};
PID_Struct pid_z_speed = {.kp = 0.0f, .ki = 0.0f, .kd = 0.0f};

void App_Flight_Set_Speed(Remote_Struct *remote_data, Flight_Status flight_status)
{
    switch (flight_status)
    {
    case IDLE: // 空闲, 加锁状态，电机转速为0
        motor_left_top.speed = 0;
        motor_right_top.speed = 0;
        motor_right_bottom.speed = 0;
        motor_left_bottom.speed = 0;
        break;
    case FLYING: // 飞行
        /* code */
        // 加入遥控控制（对角转动方向相同来避免自转，右上左下逆时针，左上右下顺时针）
        // 遥控杆向上推，俯仰角pit变大，后边电机转速快，飞机想前飞
        // 遥控杆向右推，横滚角rol变大，左边电机转速快，飞机向右飞
        // 旋转遥控杆向右推，偏航角yaw变大，右上，左下电机转速快，飞机顺时针旋转
        // motor_left_top.speed = remote_data->THR + ((500 - remote_data->PIT) + (remote_data->ROL - 500) - (remote_data->YAW - 500)) / 10;
        // motor_right_top.speed = remote_data->THR + ((500 - remote_data->PIT) - (remote_data->ROL - 500) + (remote_data->YAW - 500)) / 10;
        // motor_right_bottom.speed = remote_data->THR + ((remote_data->PIT - 500) - (remote_data->ROL - 500) - (remote_data->YAW - 500)) / 10;
        // motor_left_bottom.speed = remote_data->THR + ((remote_data->PIT - 500) + (remote_data->ROL - 500) + (remote_data->YAW - 500)) / 10;
        motor_left_top.speed = LIMIT(LIMIT(remote_data->THR, 0, 800) + (pid_gyro_y.output) + (pid_gyro_x.output) + (pid_gyro_z.output), 0, 1000);
        motor_right_top.speed = LIMIT(LIMIT(remote_data->THR, 0, 800) + (pid_gyro_y.output) - (pid_gyro_x.output) - (pid_gyro_z.output), 0, 1000);
        motor_right_bottom.speed = LIMIT(LIMIT(remote_data->THR, 0, 800) - (pid_gyro_y.output) - (pid_gyro_x.output) + (pid_gyro_z.output), 0, 1000);
        motor_left_bottom.speed = LIMIT(LIMIT(remote_data->THR, 0, 800) - (pid_gyro_y.output) + (pid_gyro_x.output) - (pid_gyro_z.output), 0, 1000);
        break;
    case FIX_HIGHT: // 定高
        /* todo */
        motor_left_top.speed = LIMIT(LIMIT(remote_data->THR, 0, 800) + (pid_gyro_y.output) + (pid_gyro_x.output) + (pid_gyro_z.output) + LIMIT(pid_z_speed.output, -150, 150), 0, 1000);
        motor_right_top.speed = LIMIT(LIMIT(remote_data->THR, 0, 800) + (pid_gyro_y.output) - (pid_gyro_x.output) - (pid_gyro_z.output) + LIMIT(pid_z_speed.output, -150, 150), 0, 1000);
        motor_right_bottom.speed = LIMIT(LIMIT(remote_data->THR, 0, 800) - (pid_gyro_y.output) - (pid_gyro_x.output) + (pid_gyro_z.output) + LIMIT(pid_z_speed.output, -150, 150), 0, 1000);
        motor_left_bottom.speed = LIMIT(LIMIT(remote_data->THR, 0, 800) - (pid_gyro_y.output) + (pid_gyro_x.output) - (pid_gyro_z.output) + LIMIT(pid_z_speed.output, -150, 150), 0, 1000);
        break;
    case FAULE: // 故障
        /* 电机转速缓慢将为0，当为0时发送任务通知 */
        if (motor_left_top.speed > 0)
        {
            motor_left_top.speed -= 10;
            if (motor_left_top.speed < 0)
            {
                motor_left_top.speed = 0;
            }
        }
        if (motor_right_top.speed > 0)
        {
            motor_right_top.speed -= 10;
            if (motor_right_top.speed < 0)
            {
                motor_right_top.speed = 0;
            }
        }
        if (motor_right_bottom.speed > 0)
        {
            motor_right_bottom.speed -= 10;
            if (motor_right_bottom.speed < 0)
            {
                motor_right_bottom.speed = 0;
            }
        }
        if (motor_left_bottom.speed > 0)
        {
            motor_left_bottom.speed -= 10;
            if (motor_left_bottom.speed < 0)
            {
                motor_left_bottom.speed = 0;
            }
        }

        // 当都减为0时发送任务通知，重置飞机和油门状态
        if (motor_left_top.speed == 0 && motor_right_top.speed == 0 && motor_right_bottom.speed == 0 && motor_left_bottom.speed == 0)
        {
            // 故障处理完成
            xTaskNotifyGive(comm_task_handle);
        }
        break;
    }

    // 安全停机 todo

    Inf_Motor_Set_PWM(&motor_left_top);
    Inf_Motor_Set_PWM(&motor_right_top);
    Inf_Motor_Set_PWM(&motor_right_bottom);
    Inf_Motor_Set_PWM(&motor_left_bottom);
}

Gyro_Struct last_gyro;
void App_Flight_Get_Gyro_Acc(Gyro_Acc_Struct *gyro_acc)
{
    // 包含I2C时序,需要进入临界区
    taskENTER_CRITICAL();
    Inf_MPU6050_Read(gyro_acc);
    taskEXIT_CRITICAL();
    // 需要进行滤波
    // 角速度采用一阶低通滤波
    gyro_acc->gyro.x = Com_Filter_LowPass(gyro_acc->gyro.x, last_gyro.x);
    gyro_acc->gyro.y = Com_Filter_LowPass(gyro_acc->gyro.y, last_gyro.y);
    gyro_acc->gyro.z = Com_Filter_LowPass(gyro_acc->gyro.z, last_gyro.z);
    // 加速度采用卡尔曼滤波
    gyro_acc->acc.x = Com_Filter_KalmanFilter(&kfs[0], gyro_acc->acc.x);
    gyro_acc->acc.y = Com_Filter_KalmanFilter(&kfs[1], gyro_acc->acc.y);
    gyro_acc->acc.z = Com_Filter_KalmanFilter(&kfs[2], gyro_acc->acc.z);
}

void App_Flight_Get_EulerAngle(Gyro_Acc_Struct *gyro_acc, EulerAngle_Struct *euler_angle, float dt)
{
    Com_IMU_GetEulerAngle(gyro_acc, euler_angle, dt);
}

void App_Flight_Calculate_PID(Gyro_Acc_Struct *gyro_acc, EulerAngle_Struct *euler_angle, Remote_Struct *remote_data, float dt)
{
    // 计算俯仰角PID
    pid_pitch.desire = (remote_data->PIT - 500) * 0.02; // 期望
    pid_pitch.measure = euler_angle->pitch;             // 测量
    pid_gyro_y.measure = gyro_acc->gyro.y * Gyro_G;     // 测量
    Com_PID_Cascade(&pid_pitch, &pid_gyro_y, dt);       // 计算

    // 计算横滚角PID
    pid_roll.desire = (remote_data->ROL - 500) * 0.02; // 期望
    pid_roll.measure = euler_angle->roll;              // 测量
    pid_gyro_x.measure = gyro_acc->gyro.x * Gyro_G;    // 测量
    Com_PID_Cascade(&pid_roll, &pid_gyro_x, dt);       // 计算

    // 计算偏航角PID
    pid_yaw.desire = (remote_data->YAW - 500) * 0.02; // 期望
    pid_yaw.measure = euler_angle->yaw;               // 测量
    pid_gyro_z.measure = gyro_acc->gyro.z * Gyro_G;   // 测量
    Com_PID_Cascade(&pid_yaw, &pid_gyro_z, dt);       // 计算
}

uint16_t last_height = 0;
float last_z_speed = 0;
float static_acc_z = 0; // 静态加速度

void App_Flight_PID_Fix_Height(uint16_t height, uint16_t target_height, float dt)
{
    // 输入值：外环目标高度，测量高度
    //        内环测量值z轴速度
    pid_height.desire = target_height; // 期望
    pid_height.measure = height;       // 测量

    // 计算z轴速度
    // 1高度的微分
    float z1_speed = (height - last_height) / dt; // 单位：m/s
    last_height = height;                         // 保存上一次高度
    // 加速度积分 v=v0+at
    float acc_z = Com_IMU_GetNormAccZ() - static_acc_z;
    float z2_speed = last_z_speed + acc_z * dt; // 单位：m/s
    // 采用混合算法
    pid_z_speed.measure = 0.02 * z1_speed + 0.98 * z2_speed; // 测量
    last_z_speed = pid_z_speed.measure;                      // 保存上一次速度
    Com_PID_Cascade(&pid_height, &pid_z_speed, dt);          // 计算
}
