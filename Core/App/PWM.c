//
// Created by 34343 on 2026/4/13.
//

#include "PWM.h"

volatile uint32_t total_Channel1 = 0;
volatile uint32_t total_Channel2 = 0;
volatile uint32_t total_Channel3 = 0;
volatile uint32_t total_Channel4 = 0;
volatile uint32_t PWM_Channel1_Count = 0;
volatile uint32_t PWM_Channel2_Count = 0;
volatile uint32_t PWM_Channel3_Count = 0;
volatile uint32_t PWM_Channel4_Count = 0;
volatile uint8_t PWM_Channel1_State = 0;
volatile uint8_t PWM_Channel2_State = 0;
volatile uint8_t PWM_Channel3_State = 0;
volatile uint8_t PWM_Channel4_State = 0;

void PWM_Init(void) {
    HAL_TIM_Base_Start_IT(&htim8);
    __HAL_TIM_MOE_ENABLE(&htim8);
}

void PWM_Set(uint32_t Num,uint8_t Channel,uint32_t Hz) {
    uint32_t ARR_Num = 1000000/Hz;
    TIM8->ARR = ARR_Num;
    TIM8->CCR1 = ARR_Num/2;
    TIM8->CCR2 = ARR_Num/2;
    TIM8->CCR3 = ARR_Num/2;
    TIM8->CCR4 = ARR_Num/2;

    switch(Channel) {
        case 1 : HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_1);total_Channel1 = Num; PWM_Channel1_State=1; break;
        case 2 : HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_2);total_Channel2 = Num; PWM_Channel2_State=1; break;
        case 3 : HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_3);total_Channel3 = Num; PWM_Channel3_State=1; break;
        case 4 : HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_4);total_Channel4 = Num; PWM_Channel4_State=1; break;
        default: break;
    }
}



