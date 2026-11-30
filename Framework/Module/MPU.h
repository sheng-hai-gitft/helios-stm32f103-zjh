/*
 * MPU.h
 *
 *  Created on: 2026年10月26日
 *      Author: 19891
 */
#ifndef __MPU_H
#define __MPU_H

#include "stm32f1xx_hal.h"

// 设备地址：AD0引脚接地时为0x68，左移1位 = 0xD0；AD0接3.3V则改为 0xD2
#define MPU6050_ADDR  0xD0


// 原始数据结构体
typedef struct {
    int16_t acc_x;
    int16_t acc_y;
    int16_t acc_z;
    int16_t temp;
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
} MPU6050_RawData_t;

// 转换后物理值结构体
typedef struct {
    float acc_x_g;   // 加速度，单位 g
    float acc_y_g;
    float acc_z_g;
    float temp_c;    // 温度，单位 ℃
    float gyro_x_dps;// 角速度，单位 °/s
    float gyro_y_dps;
    float gyro_z_dps;
} MPU6050_Data_t;

uint8_t MPU6050_Init(void);
uint8_t MPU6050_ReadRawData(MPU6050_RawData_t *data);
uint8_t MPU6050_GetData(MPU6050_Data_t *data);
__weak void I2C1_Bus_Reset(void);

#endif

