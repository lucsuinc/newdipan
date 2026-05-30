//
// Created by 34343 on 2026/5/15.
//


#ifndef NEWDIPAN_RINGBUFFER_H
#define NEWDIPAN_RINGBUFFER_H

#include "main.h"
#include <string.h>

uint8_t RingBuffer_Write(uint8_t *Data_Array,uint8_t length);
uint8_t RingBuffer_Read(uint8_t *Command);

#endif //NEWDIPAN_RINGBUFFER_H