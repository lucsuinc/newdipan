//
// Created by 34343 on 2026/5/16.
//

#include "LineFlow.h"

volatile LINE_FLOW_STATE LF_STATE    = LF_IDLE;
volatile uint8_t LINE_FLOW_BUFFER[8] = {0};
volatile uint8_t LF_ReceiveData      = 0;
static uint8_t Cmd                   = 0x00;

LineTrack_t LT = {0};

int8_t LF_Weight[8] = {-7, -5, -3, -1, 1, 3, 5, 7};

void LineFlow_Init(void)
{
    Cmd = 0x00;
    HAL_UART_Transmit(&huart5, &Cmd, 1, 100);
    HAL_Delay(10);

    LT.error        = 0;
    LT.last_error   = 0;
    LT.active_count = 0;
    LT.first_active = -1;
    LT.last_active  = -1;
    LT.state        = TRACK_NORMAL;
    LT.cross_count  = 0;
    LT.is_running   = 0;
}

uint8_t LineFlow_ReadState(void)
{
    if (LF_STATE != LF_IDLE) {
        return 0;
    }

    Cmd = 0x01;
    HAL_UART_Transmit_IT(&huart5, &Cmd, 1);
    LF_STATE = LF_SEND_STATE;
    return 1;
}

uint8_t LF_GetResult(void)
{
    if (LF_STATE == LF_SUCCESS) {
        LF_STATE = LF_IDLE;
        return 1;
    }

    if (LF_STATE == LF_ERROR) {
        LF_STATE = LF_IDLE;
        return 0;
    }

    return 0;
}

void LineFlow_GetLineState(volatile uint8_t *Data)
{
    for (uint8_t i = 0; i < 8; i++) {
        LINE_FLOW_BUFFER[i] = (*Data >> i) & 0x01;
    }
}

// 旧版加权和，仅用于对比
int LineFlow_SendError(void)
{
    int error = 0;
    error += LINE_FLOW_BUFFER[0] * (-4);
    error += LINE_FLOW_BUFFER[1] * (-3);
    error += LINE_FLOW_BUFFER[2] * (-2);
    error += LINE_FLOW_BUFFER[3] * (-1);
    error += LINE_FLOW_BUFFER[4] * (1);
    error += LINE_FLOW_BUFFER[5] * (2);
    error += LINE_FLOW_BUFFER[6] * (3);
    error += LINE_FLOW_BUFFER[7] * (4);
    return error;
}

TrackState_e LineFlow_DetectState(void)
{
    LT.active_count = 0;
    LT.first_active = -1;
    LT.last_active  = -1;

    for (uint8_t i = 0; i < 8; i++) {
        if (LINE_FLOW_BUFFER[i]) {
            LT.active_count++;
            if (LT.first_active == -1) {
                LT.first_active = i;
            }
            LT.last_active = i;
        }
    }

    // 先判断丢线
    if (LT.active_count == 0) {
        LT.state = TRACK_LOST;
        return LT.state;
    }

    // 全黑或停止线
    if (LT.active_count >= 7) {
        LT.state = TRACK_STOP;
        return LT.state;
    }

    // 路口判断
    if (LT.active_count >= 4) {
        uint8_t left_zone  = LINE_FLOW_BUFFER[0] || LINE_FLOW_BUFFER[1];
        uint8_t right_zone = LINE_FLOW_BUFFER[6] || LINE_FLOW_BUFFER[7];
        uint8_t mid_zone   = LINE_FLOW_BUFFER[3] && LINE_FLOW_BUFFER[4];

        if (left_zone && right_zone) {
            LT.state = TRACK_CROSS;
        } else if (left_zone) {
            LT.state = mid_zone ? TRACK_T_LEFT : TRACK_LEFT_90;
        } else if (right_zone) {
            LT.state = mid_zone ? TRACK_T_RIGHT : TRACK_RIGHT_90;
        } else {
            LT.state = TRACK_NORMAL;
        }
        return LT.state;
    }

    // 1~3 个触发：正常循迹
    LT.state = TRACK_NORMAL;
    return LT.state;
}

int LineFlow_CalcError(void)
{
    LT.state = LineFlow_DetectState();

    int8_t LF_Weight_Sum = 0;
    uint8_t count = 0;

    for (uint8_t i = 0; i < 8; i++) {
        if (LINE_FLOW_BUFFER[i]) {
            LF_Weight_Sum += LF_Weight[i];
            count++;
        }
    }

    switch (LT.state) {
        case TRACK_NORMAL:
            if (count > 0) {
                LT.error = LF_Weight_Sum / (int8_t)count;
            } else {
                LT.error = 0;
            }
            LT.last_error = LT.error;
            break;

        case TRACK_LOST:
            if (LT.last_error > 0) {
                LT.error = 10;
            } else if (LT.last_error < 0) {
                LT.error = -10;
            } else {
                LT.error = -10;   // 默认左找线
            }
            break;

        case TRACK_CROSS:
        case TRACK_T_LEFT:
        case TRACK_T_RIGHT:
            LT.error = 0;
            break;

        case TRACK_LEFT_90:
            LT.error = -10;
            LT.last_error = LT.error;
            break;

        case TRACK_RIGHT_90:
            LT.error = 10;
            LT.last_error = LT.error;
            break;

        case TRACK_STOP:
            LT.error = 0;
            break;

        default:
            LT.error = 0;
            break;
    }

    return LT.error;
}
