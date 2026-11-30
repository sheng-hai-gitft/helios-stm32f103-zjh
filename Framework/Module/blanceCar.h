#ifndef INC_BLANCECAR_H_
#define INC_BLANCECAR_H_

#include "stm32f1xx_hal.h"

extern TIM_HandleTypeDef htim2;

void start(void);
void driveA(void);
void retreatA(void);
void driveB(void);
void retreatB(void);
void breakA(void);
void breakB(void);
void speedA(float a);
void speedB(float b);
void blance(int d,float x);

#endif
