//
// Created by 34343 on 2026/5/16.
//

#ifndef NEWDIPAN_PWM_H
#define NEWDIPAN_PWM_H

#include "main.h"
#include "tim.h"

volatile extern uint32_t total_Channel1 ;
volatile extern uint32_t total_Channel2 ;
volatile extern uint32_t total_Channel3 ;
volatile extern uint32_t total_Channel4 ;
volatile extern uint32_t PWM_Channel1_Count ;
volatile extern uint32_t PWM_Channel2_Count ;
volatile extern uint32_t PWM_Channel3_Count ;
volatile extern uint32_t PWM_Channel4_Count ;
volatile extern uint8_t PWM_Channel1_State ;
volatile extern uint8_t PWM_Channel2_State ;
volatile extern uint8_t PWM_Channel3_State ;
volatile extern uint8_t PWM_Channel4_State ;

void PWM_Init(void);
void PWM_Set(uint32_t Num,uint8_t Channel,uint32_t Hz);


#endif //NEWDIPAN_PWM_H