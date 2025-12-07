#include "Inf_MPU6050.h"

Gyro_Acc_Struct gyro_acc_bias;

void Inf_MPU6050_Writebyte(uint8_t reg, uint8_t data)
{
    HAL_I2C_Mem_Write(&hi2c1, MPU_IIC_ADDR_W, reg, I2C_MEMADD_SIZE_8BIT, &data, 1, 1000);
}

void Inf_MPU6050_Readbyte(uint8_t reg, uint8_t *data)
{
    HAL_I2C_Mem_Read(&hi2c1, MPU_IIC_ADDR_R, reg, I2C_MEMADD_SIZE_8BIT, data, 1, 1000);
}

void Inf_MPU6050_Writebytes(uint8_t reg, uint8_t *data, uint8_t len)
{
    HAL_I2C_Mem_Write(&hi2c1, MPU_IIC_ADDR_W, reg, I2C_MEMADD_SIZE_8BIT, data, len, 1000);
}

void Inf_MPU6050_Readbytes(uint8_t reg, uint8_t *data, uint8_t len)
{
    HAL_I2C_Mem_Read(&hi2c1, MPU_IIC_ADDR_R, reg, I2C_MEMADD_SIZE_8BIT, data, len, 1000);
}
// 零偏校准--获取平均偏差
void Inf_MPU6050_Calibrate(void);

void Inf_MPU6050_Init(void)
{
    // 初始化I2C总线

    // 复位MPU6050：复位———延时——唤醒
    Inf_MPU6050_Writebyte(MPU_PWR_MGMT1_REG, 0x80); // 复位
    HAL_Delay(100);                                 // 延时
    Inf_MPU6050_Writebyte(MPU_PWR_MGMT1_REG, 0x00); // 唤醒
    // 设置量程：加速度：2g(3<<3)，陀螺仪：2000dps(0)
    Inf_MPU6050_Writebyte(MPU_ACCEL_CFG_REG, 3 << 3); // 加速度
    Inf_MPU6050_Writebyte(MPU_GYRO_CFG_REG, 0);       // 陀螺仪
    // 设置低通滤波器
    Inf_MPU6050_Writebyte(MPU_CFG_REG, 2);
    // 设置采样频率
    Inf_MPU6050_Writebyte(MPU_SAMPLE_RATE_REG, 1);
    // 关闭中断 关闭i2c拓展 关闭FIFO
    Inf_MPU6050_Writebyte(MPU_INT_EN_REG, 0);
    Inf_MPU6050_Writebyte(MPU_I2CMST_CTRL_REG, 0);
    Inf_MPU6050_Writebyte(MPU_FIFO_EN_REG, 0);
    // 配置时钟
    Inf_MPU6050_Writebyte(MPU_PWR_MGMT1_REG, 0x01); // 配置时钟
    // 启动传感器
    Inf_MPU6050_Writebyte(MPU_PWR_MGMT1_REG, 0x00); // 启动
    // 解决零偏
    Inf_MPU6050_Calibrate(); // 零偏校准
}
// 读取加速度
void Inf_MPU6050_Read_Acc(Acc_Struct *acc)
{
    uint8_t data[6];
    Inf_MPU6050_Readbytes(MPU_ACCEL_XOUTH_REG, data, 6); // 读取加速度
    acc->x = (data[0] << 8) | data[1];                   // 加速度
    acc->y = (data[2] << 8) | data[3];                   // 加速度
    acc->z = (data[4] << 8) | data[5];                   // 加速度
}

// 读取陀螺仪
void Inf_MPU6050_Read_Gyro(Gyro_Struct *gyro)
{
    uint8_t data[6];
    Inf_MPU6050_Readbytes(MPU_GYRO_XOUTH_REG, data, 6); // 读取陀螺仪
    gyro->x = (data[0] << 8) | data[1];                 // 陀螺仪
    gyro->y = (data[2] << 8) | data[3];                 // 陀螺仪
    gyro->z = (data[4] << 8) | data[5];                 // 陀螺仪
}

void Inf_MPU6050_Read(Gyro_Acc_Struct *gyro_acc)
{
    Inf_MPU6050_Read_Acc(&gyro_acc->acc);   // 读取加速度
    Inf_MPU6050_Read_Gyro(&gyro_acc->gyro); // 读取陀螺仪

    gyro_acc->acc.x -= gyro_acc_bias.acc.x; // 减去零偏
    gyro_acc->acc.y -= gyro_acc_bias.acc.y; // 减去零偏
    gyro_acc->acc.z -= gyro_acc_bias.acc.z; // 减去零偏

    gyro_acc->gyro.x -= gyro_acc_bias.gyro.x; // 减去零偏
    gyro_acc->gyro.y -= gyro_acc_bias.gyro.y; // 减去零偏
    gyro_acc->gyro.z -= gyro_acc_bias.gyro.z; // 减去零偏
}

void Inf_MPU6050_Calibrate(void)
{
    // 判断飞机是否停稳
    // 连续100次,当前读的数据与上一次读的数据相差小于100
    uint8_t count = 0;
    Gyro_Struct last_gyro;
    Gyro_Struct cur_gyro;
    Inf_MPU6050_Read_Gyro(&last_gyro); // 读取陀螺仪
    HAL_Delay(2);
    while (count < 100)
    {
        Inf_MPU6050_Read_Gyro(&cur_gyro);                                                                                      // 读取陀螺仪
        if (ABS(cur_gyro.x - last_gyro.x) < 100 && ABS(cur_gyro.y - last_gyro.y) < 100 && ABS(cur_gyro.z - last_gyro.z) < 100) // 相差小于100
        {
            count++; // 计数
        }
        else
        {
            count = 0; // 重置
        }
        last_gyro = cur_gyro; // 更新
        HAL_Delay(2);
    }
    // 连续200次获取平均值
    Gyro_Acc_Struct gyro_acc_temp;
    int32_t gyro_acc_sum[6] = {0};
    for (uint8_t i = 0; i < 200; i++)
    {
        Inf_MPU6050_Read(&gyro_acc_temp); // 读取陀螺仪
        gyro_acc_sum[0] += gyro_acc_temp.acc.x;
        gyro_acc_sum[1] += gyro_acc_temp.acc.y;
        gyro_acc_sum[2] += gyro_acc_temp.acc.z;

        gyro_acc_sum[3] += gyro_acc_temp.gyro.x;
        gyro_acc_sum[4] += gyro_acc_temp.gyro.y;
        gyro_acc_sum[5] += gyro_acc_temp.gyro.z - 16384; //-2g -g 0 g 2g
        HAL_Delay(2);
    }
    // 计算平均值
    gyro_acc_bias.acc.x = gyro_acc_sum[0] / 200;
    gyro_acc_bias.acc.y = gyro_acc_sum[1] / 200;
    gyro_acc_bias.acc.z = gyro_acc_sum[2] / 200;

    gyro_acc_bias.gyro.x = gyro_acc_sum[3] / 200;
    gyro_acc_bias.gyro.y = gyro_acc_sum[4] / 200;
    gyro_acc_bias.gyro.z = gyro_acc_sum[5] / 200;
}
