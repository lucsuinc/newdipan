//
// Created by 34343 on 2026/4/13.
//

#ifndef NEWDIPAN_CONTROL_H
#define NEWDIPAN_CONTROL_H

#include "PWM.h"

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

void Control_Init(void);
void Control_Stop(uint8_t value);
void Rotate(uint8_t value,uint8_t State);
void Control_Mode(uint32_t PWM_Num,uint32_t Hz,uint8_t state);

#endif //DIANJI_CONTROL_H