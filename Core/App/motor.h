//
// Created by 34343 on 2026/5/10.
//

#define En1_On HAL_GPIO_WritePin(En1_GPIO_Port, En1_Pin, GPIO_PIN_SET)
#define En1_Off HAL_GPIO_WritePin(En1_GPIO_Port, En1_Pin, GPIO_PIN_RESET)
#define Dir1_On HAL_GPIO_WritePin(Dir1_GPIO_Port, Dir1_Pin, GPIO_PIN_SET)
#define Dir1_Off HAL_GPIO_WritePin(Dir1_GPIO_Port, Dir1_Pin, GPIO_PIN_RESET)
#define En2_On HAL_GPIO_WritePin(En2_GPIO_Port, En2_Pin, GPIO_PIN_SET)
#define En2_Off HAL_GPIO_WritePin(En2_GPIO_Port, En2_Pin, GPIO_PIN_RESET)
#define Dir2_Off HAL_GPIO_WritePin(Dir2_GPIO_Port, Dir2_Pin, GPIO_PIN_SET)
#define Dir2_On HAL_GPIO_WritePin(Dir2_GPIO_Port, Dir2_Pin, GPIO_PIN_RESET)
#define En3_On HAL_GPIO_WritePin(En3_GPIO_Port, En3_Pin, GPIO_PIN_SET)
#define En3_Off HAL_GPIO_WritePin(En3_GPIO_Port, En3_Pin, GPIO_PIN_RESET)
#define Dir3_On HAL_GPIO_WritePin(Dir3_GPIO_Port, Dir3_Pin, GPIO_PIN_SET)
#define Dir3_Off HAL_GPIO_WritePin(Dir3_GPIO_Port, Dir3_Pin, GPIO_PIN_RESET)
#define En4_On HAL_GPIO_WritePin(En4_GPIO_Port, En4_Pin, GPIO_PIN_SET)
#define En4_Off HAL_GPIO_WritePin(En4_GPIO_Port, En4_Pin, GPIO_PIN_RESET)
#define Dir4_Off HAL_GPIO_WritePin(Dir4_GPIO_Port, Dir4_Pin, GPIO_PIN_SET)
#define Dir4_On HAL_GPIO_WritePin(Dir4_GPIO_Port, Dir4_Pin, GPIO_PIN_RESET)


#ifndef NEWDIPAN_MOTOR_H
#define NEWDIPAN_MOTOR_H

#include "main.h"

void Motor_Init(void);
void Motor_On(void);
void Motor_Back(void);
void Motor_Turn_Left(void);
void Motor_Turn_Right(void);
void Motor_SetState(uint8_t *Mode,uint32_t PWM_Num,uint32_t Hz);


#endif