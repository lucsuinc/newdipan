//
// Created by 34343 on 2026/5/16.
//

#ifndef NEWDIPAN_LINEFLOW_H
#define NEWDIPAN_LINEFLOW_H

#include "main.h"
#include "usart.h"

// ==================== 通信状态 ====================
typedef enum {
    LF_IDLE          = 0,
    LF_SEND_STATE    = 1,
    LF_RECEIVE_STATE = 2,
    LF_SUCCESS       = 3,
    LF_ERROR         = 4,
} LINE_FLOW_STATE;

// ==================== 路况状态 ====================
typedef enum {
    TRACK_NORMAL    = 0,   // 正常循迹
    TRACK_LOST      = 1,   // 丢线
    TRACK_CROSS     = 2,   // 十字路口
    TRACK_T_LEFT    = 3,   // 左T字
    TRACK_T_RIGHT   = 4,   // 右T字
    TRACK_T_ALL     = 5,   // 三岔
    TRACK_LEFT_90   = 6,   // 左直角
    TRACK_RIGHT_90  = 7,   // 右直角
    TRACK_STOP      = 8,   // 停止线
    TRACK_STATE_NUM = 9,
} TrackState_e;

// ==================== 路口动作 ====================
typedef enum {
    ACTION_STRAIGHT = 0,
    ACTION_LEFT,
    ACTION_RIGHT,
    ACTION_STOP,
    ACTION_UTURN,
} TrackAction_e;

// ==================== 循迹结构体 ====================
typedef struct {
    int          error;         // 当前误差
    int          last_error;    // 上次误差（丢线恢复用）
    int          active_count;  // 触发传感器数量
    int          first_active;  // 最左触发位置
    int          last_active;   // 最右触发位置
    TrackState_e state;         // 当前路况
    int          cross_count;   // 路口计数
    uint8_t      is_running;    // 是否正在运行
} LineTrack_t;

// ==================== 全局变量 ====================
extern volatile LINE_FLOW_STATE LF_STATE;
extern volatile uint8_t         LF_ReceiveData;
extern volatile uint8_t         LINE_FLOW_BUFFER[8];
extern LineTrack_t              LT;

// ==================== 函数声明 ====================
void         LineFlow_Init(void);
uint8_t      LineFlow_ReadState(void);
uint8_t      LF_GetResult(void);
void         LineFlow_GetLineState(volatile uint8_t *Data);
TrackState_e LineFlow_DetectState(void);
int          LineFlow_CalcError(void);
int          LineFlow_SendError(void);

#endif // NEWDIPAN_LINEFLOW_H
