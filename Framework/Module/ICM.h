/*
 * ICM.h
 *
 *  Created on: 2026年11月4日
 *      Author: 19891
 */

#ifndef INC_ICM_H_
#define INC_ICM_H_

#include "stm32f1xx_hal.h"


typedef struct {
    int16_t acc_x;
    int16_t acc_y;
    int16_t acc_z;
    int16_t temp;
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
} ICM_RawData_t;

// 转换后物理值结构体
typedef struct {
    float acc_x_g;   // 加速度，单位 g
    float acc_y_g;
    float acc_z_g;
    float temp_c;    // 温度，单位 ℃
    float gyro_x_dps;// 角速度，单位 °/s
    float gyro_y_dps;
    float gyro_z_dps;
} ICM_Data_t;


void ICM_SEND(uint8_t a,uint8_t b);
uint8_t ICM_READ1(uint8_t a);
uint8_t  ICM_READ2(uint8_t a,uint8_t b, uint8_t *buf);
uint8_t ICM_Init();
int ICM_GetData(ICM_Data_t *data);
int ICM_ReadRawData(ICM_RawData_t *data);
void I2C1_Bus_Reset(void);




#endif /* INC_ICM_H_ */
