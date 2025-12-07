#include "Inf_SI24R1.h"

uint8_t TX_ADDRESS[TX_ADR_WIDTH] = {0x0A, 0x01, 0x07, 0x0E, 0x01}; // 定义一个静态发送地址

// 交换一个字节
static uint8_t SPI_RW(uint8_t byte)
{
	uint8_t read_byte = 0;
	HAL_SPI_TransmitReceive(&hspi1, &byte, &read_byte, 1, 1000);
	return read_byte;
}

/********************************************************
函数功能：写寄存器的值（单字节）
入口参数：reg:寄存器映射地址（格式：WRITE_REG｜reg）
					value:寄存器的值
返回  值：状态寄存器的值
*********************************************************/
uint8_t Inf_SI24R1_Write_Byte(uint8_t cmd, uint8_t value)
{
	uint8_t status;

	SI24R1_CS_L;		  // 拉低片选信号
	status = SPI_RW(cmd); // 先写入命令
	SPI_RW(value);		  // 再写入数据
	SI24R1_CS_H;

	return (status);
}

/********************************************************
函数功能：写寄存器的值（多字节）
入口参数：reg:寄存器映射地址（格式：WRITE_REG｜reg）
					pBuf:写数据首地址
					bytes:写数据字节数
返回  值：状态寄存器的值
*********************************************************/
uint8_t Inf_SI24R1_Write_Bytes(uint8_t cmd, const uint8_t *pBuf, uint8_t length)
{
	uint8_t status, byte_ctr;

	SI24R1_CS_L;
	status = SPI_RW(cmd);
	for (byte_ctr = 0; byte_ctr < length; byte_ctr++)
		SPI_RW(*pBuf++);
	SI24R1_CS_H;

	return (status);
}

/********************************************************
函数功能：读取寄存器的值（单字节）
入口参数：reg:寄存器映射地址（格式：READ_REG｜reg）
返回  值：寄存器值
*********************************************************/
uint8_t Inf_SI24R1_Read_Byte(uint8_t cmd)
{
	uint8_t value;

	SI24R1_CS_L;
	SPI_RW(cmd);
	value = SPI_RW(0);
	SI24R1_CS_H;

	return (value);
}

/********************************************************
函数功能：读取寄存器的值（多字节）
入口参数：reg:寄存器映射地址（READ_REG｜reg）
					pBuf:接收缓冲区的首地址
					bytes:读取字节数
返回  值：状态寄存器的值
*********************************************************/
uint8_t Inf_SI24R1_Read_Bytes(uint8_t cmd, uint8_t *pBuf, uint8_t length)
{
	uint8_t status, byte_ctr;

	SI24R1_CS_L;
	status = SPI_RW(cmd);
	for (byte_ctr = 0; byte_ctr < length; byte_ctr++)
		pBuf[byte_ctr] = SPI_RW(0); // 读取数据，低字节在前
	SI24R1_CS_H;

	return (status);
}

/********************************************************
函数功能：SI24R1接收模式初始化
入口参数：无
返回  值：无
*********************************************************/
void Inf_SI24R1_RX_Mode(void)
{
	SI24R1_CE_L;
	Inf_SI24R1_Write_Bytes(SI24R1_WRITE_REG + RX_ADDR_P0, TX_ADDRESS, TX_ADR_WIDTH); // 接收设备接收通道0使用和发送设备相同的发送地址
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + EN_AA, 0x01);							 // 使能接收通道0自动应答
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + EN_RXADDR, 0x01);						 // 使能接收通道0
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + RF_CH, CHANNEL);						 // 选择射频通道40
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + RX_PW_P0, TX_PLOAD_WIDTH);				 // 接收通道0选择和发送通道相同有效数据宽度
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + RF_SETUP, 0x0f);						 // 数据传输率2Mbps，发射功率7dBm
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + CONFIG, 0x0f);							 // CRC使能，16位CRC校验，上电，接收模式
	// Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + STATUS, 0xff);							// 清除所有的中断标志位
	SI24R1_CE_H; // 拉高CE启动接收设备
}

/********************************************************
函数功能：SI24R1发送模式初始化
入口参数：无
返回  值：无
*********************************************************/
void Inf_SI24R1_TX_Mode(void)
{
	SI24R1_CE_L;
	Inf_SI24R1_Write_Bytes(SI24R1_WRITE_REG + TX_ADDR, TX_ADDRESS, TX_ADR_WIDTH);	 // 写入发送地址
	Inf_SI24R1_Write_Bytes(SI24R1_WRITE_REG + RX_ADDR_P0, TX_ADDRESS, TX_ADR_WIDTH); // 为了应答接收设备，接收通道0地址和发送地址相同

	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + EN_AA, 0x01);		// 使能接收通道0自动应答
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + EN_RXADDR, 0x01);	// 使能接收通道0
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + SETUP_RETR, 0x0a); // 自动重发延时等待250us+86us，自动重发10次
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + RF_CH, CHANNEL);	// 选择射频通道40
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + RF_SETUP, 0x0f);	// 数据传输率2Mbps，发射功率7dBm
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + CONFIG, 0x0e);		// CRC使能，16位CRC校验，上电
	SI24R1_CE_H;												// SI24R1_CE_H;
}

/********************************************************
函数功能：读取接收数据
入口参数：rxbuf:接收数据存放首地址
返回  值：0:接收到数据
		  1:没有接收到数据
*********************************************************/
uint8_t Inf_SI24R1_RxPacket(uint8_t *rxbuf)
{
	uint8_t state;
	state = Inf_SI24R1_Read_Byte(STATUS);					 // 读取状态寄存器的值
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + STATUS, state); // 清除RX_DS中断标志

	if (state & RX_DR) // 接收到数据
	{
		Inf_SI24R1_Read_Bytes(RD_RX_PLOAD, rxbuf, TX_PLOAD_WIDTH); // 读取数据
		Inf_SI24R1_Write_Byte(FLUSH_RX, 0xff);					   // 清除RX FIFO寄存器
		return 0;
	}
	return 1; // 没收到任何数据
}

/********************************************************
函数功能：发送一个数据包
入口参数：txbuf:要发送的数据
返回  值：0x10:达到最大重发次数，发送失败
		  0x20:发送成功
		  0xff:发送失败
*********************************************************/
uint8_t Inf_SI24R1_TxPacket(uint8_t *txbuf)
{
	uint8_t state;
	SI24R1_CE_L;												// CE拉低，使能SI24R1配置
	Inf_SI24R1_Write_Bytes(WR_TX_PLOAD, txbuf, TX_PLOAD_WIDTH); // 写数据到TX FIFO,32个字节
	SI24R1_CE_H;												// CE置高，使能发送
	state = Inf_SI24R1_Read_Byte(STATUS);						// 读取状态寄存器的值
	while (state & (MAX_RT | TX_DS) == 0)						// 等待发送完成
	{
		state = Inf_SI24R1_Read_Byte(STATUS); // 读取状态寄存器的值
	}
	Inf_SI24R1_Write_Byte(SI24R1_WRITE_REG + STATUS, state); // 清除TX_DS或MAX_RT中断标志
	if (state & MAX_RT)										 // 达到最大重发次数
	{
		Inf_SI24R1_Write_Byte(FLUSH_TX, 0xff); // 清除TX FIFO寄存器
		return MAX_RT;
	}
	if (state & TX_DS) // 发送完成
	{
		return TX_DS;
	}
	return 0XFF; // 发送失败
}

static Comm_status Inf_SI24R1_Self_Check(void)
{
	uint8_t read_bytes[TX_ADR_WIDTH] = {0};
	Inf_SI24R1_Write_Bytes(SI24R1_WRITE_REG + TX_ADDR, TX_ADDRESS, TX_ADR_WIDTH); // 写入发送地址
	Inf_SI24R1_Read_Bytes(SI24R1_READ_REG + TX_ADDR, read_bytes, TX_ADR_WIDTH);	  // 读取接收地址
	for (uint8_t i = 0; i < TX_ADR_WIDTH; i++)
	{
		if (read_bytes[i] != TX_ADDRESS[i])
		{
			return COM_ERROR;
		}
	}
	return COM_OK;
}

/********************************************************
函数功能：SI24R1引脚初始化  无人机进入接收模式  遥控器进入发送模式
入口参数：无
返回  值：无
*********************************************************/
void Inf_SI24R1_Init(void)
{
	// 上电延时
	vTaskDelay(200);
	while (Inf_SI24R1_Self_Check() != COM_OK)
	{
		/* code */
		vTaskDelay(50);
	}
	debug_printfln("SI24R1 Init OK");
	Inf_SI24R1_RX_Mode(); // 进入接收模式
	debug_printfln("SI24R1 RX Mode OK");
}
