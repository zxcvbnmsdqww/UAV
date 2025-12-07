#include "Com_PID.h"

void Com_PID_Calculate(PID_Struct *pid, float dt)
{
    // 计算误差
    float error = pid->measure - pid->desire;
    // 计算积分项
    pid->integral += error * dt;
    // 计算微分项
    float derivative = (error - pid->last_error) / dt;
    // 保存上一次误差
    pid->last_error = error;
    // 计算输出
    pid->output = pid->kp * error + pid->ki * pid->integral + pid->kd * derivative;
}

void Com_PID_Cascade(PID_Struct *outter, PID_Struct *inner, float dt)
{
    // 计算外部PID
    Com_PID_Calculate(outter, dt);
    // 计算内部PID
    inner->desire = outter->output;
    Com_PID_Calculate(inner, dt);
}
