/*
 * ICM.c
 *
 *  Created on: 2026年11月4日
 *      Author: 19891
 */
#include "ICM.h"


extern I2C_HandleTypeDef hi2c1;

void ICM_SEND(uint8_t a,uint8_t b){
	HAL_I2C_Mem_Write(&hi2c1, 0xD0, a, I2C_MEMADD_SIZE_8BIT, &b, 1, 100);
}

uint8_t ICM_READ1(uint8_t a){
	uint8_t value;
    HAL_I2C_Mem_Read(&hi2c1, 0xD0,a, I2C_MEMADD_SIZE_8BIT, &value, 1, 100);
	 return value;
}

uint8_t  ICM_READ2(uint8_t a,uint8_t b, uint8_t *buf){
	HAL_StatusTypeDef ret;
	ret = HAL_I2C_Mem_Read(&hi2c1, 0xD0, a, I2C_MEMADD_SIZE_8BIT, buf, b, 100);
	if(ret != HAL_OK)
	{
		I2C1_Bus_Reset();
		return 1;
	}
	return 0;

}

uint8_t ICM_Init(){

	HAL_Delay(10);
	ICM_SEND(0x6B,0x81);
	HAL_Delay(100);
    uint8_t retry = 5;
    while(retry--)
    {
        if(ICM_READ1(0x75) == 0x12) break;
        HAL_Delay(50);
    }
    if(retry == 0||retry ==255) return 1; // 通信彻底失败
	ICM_SEND(0x6B,0x80);
	HAL_Delay(100);
	ICM_SEND(0x6B,0x01);
	 HAL_Delay(10);
	ICM_SEND(0x6C,0x00);//电源
	 HAL_Delay(10);
	ICM_SEND(0x1A,0x01);//1k Hz ，177HZ带宽
	ICM_SEND(0x1B,0x18);//500dps量程，无自检
	ICM_SEND(0x1C,0x00);//2g量程，无自检
	ICM_SEND(0x1D,0x02);//1kHz,75Hz 带宽

	ICM_SEND(0x19, 0x02);// 4. 配置采样率：400Hz

	ICM_SEND(0x1E,0x00);//无低耗模式
	ICM_SEND(0x23,0x00);//FIFO输出数据

	ICM_SEND(0x69,0x02);
	return 2;
}

int ICM_ReadRawData(ICM_RawData_t *data){
    uint8_t buf[14],i2cc;
    // 寄存器地址连续，一次性读取效率更高
    i2cc=ICM_READ2(0x3B, 14, buf);

    data->acc_x  = (int16_t)((buf[0]  << 8) | buf[1]);
    //data->acc_y  = (int16_t)((buf[2]  << 8) | buf[3]);
    data->acc_z  = (int16_t)((buf[4]  << 8) | buf[5]);
    //data->temp   = (int16_t)((buf[6]  << 8) | buf[7]);
    //data->gyro_x = (int16_t)((buf[8]  << 8) | buf[9]);
    data->gyro_y = (int16_t)((buf[10] << 8) | buf[11]);
   // data->gyro_z = (int16_t)((buf[12] << 8) | buf[13]);
    return i2cc;
}

int ICM_GetData(ICM_Data_t *data)
{
    ICM_RawData_t raw;
    uint8_t c2i;
   c2i= ICM_ReadRawData(&raw);

    // 加速度转换：±2g 对应灵敏度 16384 LSB/g
    data->acc_x_g = raw.acc_x / 16384.0f*9.8;
   // data->acc_y_g = raw.acc_y / 16384.0f*9.8;
    data->acc_z_g = raw.acc_z / 16384.0f*9.8;

    // 温度转换：官方公式 Temp = raw/340 + 36.53
    //data->temp_c  = raw.temp / 340.0f + 36.53f;

    // 陀螺仪转换：±250°/s 对应灵敏度 16.4 LSB/(°/s)
  //  data->gyro_x_dps = (raw.gyro_x / 131.0f);
    data->gyro_y_dps = (raw.gyro_y / 65.5f);
   // data->gyro_z_dps = (raw.gyro_z / 131.0f);
    return c2i;
}

void I2C1_Bus_Reset(void)
{
    // 1. 反初始化I2C外设，清空异常状态
    HAL_I2C_DeInit(&hi2c1);

    // 2. 配置SCL、SDA为开漏输出，手动发时钟强制释放总线
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOB_CLK_ENABLE();

    // I2C1 默认引脚：PB6 = SCL，PB7 = SDA
    GPIO_InitStruct.Pin = GPIO_PIN_6 | GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 拉高SDA，循环输出9个SCL脉冲，让从机释放SDA
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);
    for(uint8_t i = 0; i < 9; i++)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);
        HAL_Delay(1);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);
        HAL_Delay(1);
    }

    // 3. 重新初始化I2C外设（复用CubeMX配置好的参数）
    HAL_I2C_Init(&hi2c1);
}

