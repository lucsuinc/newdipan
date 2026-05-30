//
// Created by 34343 on 2026/5/15.
//


#include "RingBuffer.h"


#define RingBuffer_SIZE 256
#define RingBuffer_MIN_SIZE 4

uint8_t RingBuffer[RingBuffer_SIZE];
uint16_t RingBuffer_ReadIndex = 0;
uint16_t RingBuffer_WriteIndex = 0;


void RingBuffer_AddReadIndex(uint8_t Length) {
    RingBuffer_ReadIndex += Length;
    RingBuffer_ReadIndex %= RingBuffer_SIZE;
}

uint8_t RingBuffer_GetRead(uint8_t Index) {
    Index %= RingBuffer_SIZE;
    return RingBuffer[Index];
}

/* 获取未处理的数据长度 */

uint8_t RingBuffer_GetLength(void) {
    return (RingBuffer_SIZE + RingBuffer_WriteIndex - RingBuffer_ReadIndex) % RingBuffer_SIZE;
}

// 计算剩余缓冲区长度

uint8_t RingBuffer_GetRemain(void) {
    return RingBuffer_SIZE - RingBuffer_GetLength();
}

uint8_t RingBuffer_Write(uint8_t *Data_Array,uint8_t length) {
    if (length > RingBuffer_GetRemain()) {
        return 0;
    }
    if (RingBuffer_WriteIndex + length <= RingBuffer_SIZE) {
        memcpy(RingBuffer + RingBuffer_WriteIndex, Data_Array, length);
        RingBuffer_WriteIndex += length;
    } else {
        uint8_t temp = RingBuffer_SIZE - RingBuffer_WriteIndex;
        memcpy(RingBuffer + RingBuffer_WriteIndex, Data_Array, temp);
        memcpy(RingBuffer , Data_Array, length-temp);
        RingBuffer_WriteIndex = length - temp;
    }
    return length;
}

uint8_t RingBuffer_Read(uint8_t *Command) {
    while (1) {
        if (RingBuffer_GetLength() < RingBuffer_MIN_SIZE ) {
            return 0;
        }
        if (RingBuffer_GetRead(RingBuffer_WriteIndex) != 0xAA) {
            RingBuffer_AddReadIndex(1);
            continue;
        }
        uint8_t length = RingBuffer_GetRead(RingBuffer_ReadIndex + 1);
        if (RingBuffer_GetLength() < length) {
            return 0;
        }
        if (RingBuffer[RingBuffer_ReadIndex+length-1] != 0xFF) {
            RingBuffer_AddReadIndex(1);
            continue;
        }
        for (uint8_t i = 0; i < length; i++) {
            Command[i] = RingBuffer_GetRead(RingBuffer_ReadIndex + i);
        }
        RingBuffer_AddReadIndex(length);
        return length;
    }
}