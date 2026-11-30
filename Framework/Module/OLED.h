/*
 * OLED.h
 *
 *  Created on: 2026年10月26日
 *      Author: 19891
 */
#include "stdint.h"
#include "stm32f1xx_hal.h"

#ifndef __OLED_H
#define __OLED_H

#define OLED_ADDRESS  0x78

#define OLED_WIDTH   128
#define OLED_HEIGHT  64

void I2C2_Bus_Reset(void);
void OLED_Init(void);
void OLED_Clear(void);
void OLEDS(uint8_t y, uint8_t x);
void OLEDD(uint8_t data);


void OLED_ShowNumChar(uint8_t y, uint8_t x, char num);
void OLED_ShowMinus(uint8_t y, uint8_t x);
void OLED_ShowInt(uint8_t y, uint8_t x, int num);
void OLED4(uint8_t ye, uint8_t wei, float shu);
void OLED_ShowChar(uint8_t y, uint8_t x, char ch);
void OLED_ShowString(uint8_t y, uint8_t x, char *str);
void OLED_ShowArrow(uint8_t y, uint8_t x);
void OLED_Erase_Row(uint8_t y, uint8_t x_start, uint8_t x_end);

void I2C2_Bus_Release(void);

#endif
