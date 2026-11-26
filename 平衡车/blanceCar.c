#include "blanceCar.h"
/*
 *
 */
#define sensitivity 0.02
#define difficult 0.03
void start(void){
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);

}

void driveA(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET);

}

void retreatA(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET);
}
void breakA(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
}


void driveB(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);

}

void retreatB(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
}
void breakB(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
}



void speedA(float a){
	if(a<0)a=0; if(a>1)a=1;
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, (int)(800*a));
}

void speedB(float b){
	if(b<0)b=0; if(b>1)b=1;
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, (int)(800*b));
}
/*
 * 1是前倾时向后仰
 */
void blance(int d,float x){
	float c;
	c=sensitivity*x+difficult;
	speedA(sensitivity*x+difficult);
	speedB(sensitivity*x+difficult);
    if(d==1){
    	driveA();
    	driveB();
    }
    if(d==2){
    	retreatA();
    	retreatB();

    }
}




