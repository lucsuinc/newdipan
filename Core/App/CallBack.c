//
// Created by 34343 on 2026/5/16.
//

#include "CallBack.h"

#include "LineFlow.h"

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
    if (huart->Instance == UART4) {
        if (Size > 3) {
            Command = ReadBuffer[Size-2];
        }
        RingBuffer_Write(ReadBuffer, Size);
        HAL_UART_Transmit_DMA(huart, ReadBuffer, Size);
        HAL_UARTEx_ReceiveToIdle_DMA(&huart4, ReadBuffer, sizeof(ReadBuffer));
    }
    if (huart->Instance == UART5) {
        if (LF_STATE == LF_RECEIVE_STATE) {
            LineFlow_GetLineState(&LF_ReceiveData);
            LF_STATE = LF_SUCCESS;
        }
    }
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == UART5) {
        if (LF_STATE == LF_SEND_STATE) {
            LF_STATE = LF_RECEIVE_STATE;
            HAL_UARTEx_ReceiveToIdle_DMA(&huart5,(uint8_t*)&LF_ReceiveData,1);
        }
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM8 && PWM_Channel1_State == 1) {
        PWM_Channel1_Count++;
        if (PWM_Channel1_Count >= total_Channel1) {
            HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_1);
            PWM_Channel1_Count = 0;
            PWM_Channel1_State = 0;
        }
    }
    if (htim->Instance == TIM8 && PWM_Channel2_State == 1) {
        PWM_Channel2_Count++;
        if (PWM_Channel2_Count >= total_Channel2) {
            HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_2);
            PWM_Channel2_Count = 0;
            PWM_Channel2_State = 0;
        }
    }
    if (htim->Instance == TIM8 && PWM_Channel3_State == 1) {
        PWM_Channel3_Count++;
        if (PWM_Channel3_Count >= total_Channel3) {
            HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_3);
            PWM_Channel3_Count = 0;
            PWM_Channel3_State = 0;
        }
    }
    if (htim->Instance == TIM8 && PWM_Channel4_State == 1) {
        PWM_Channel4_Count++;
        if (PWM_Channel4_Count >= total_Channel4) {
            HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_4);
            PWM_Channel4_Count = 0;
            PWM_Channel4_State = 0;
        }
    }


}