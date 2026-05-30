//
// Created by 34343 on 2026/4/13.
//

#include "Control.h"


void Control_Init(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
}

void Control_Stop(uint8_t value) {
    switch (value) {
        case 1 : En1_Off; break;
        case 2 : En2_Off; break;
        case 3 : En3_Off; break;
        case 4 : En4_Off; break;
        case 0 : En1_Off; En2_Off; En3_Off; En4_Off; break;
        default: break;
    }
}

void Rotate(uint8_t value,uint8_t State) {
    switch (value) {
        case 1 : if (State == 1) {Dir1_On;} else {Dir1_Off;} break;
        case 2 : if (State == 1) {Dir2_On;} else {Dir2_Off;} break;
        case 3 : if (State == 1) {Dir3_On;} else {Dir3_Off;} break;
        case 4 : if (State == 1) {Dir4_On;} else {Dir4_Off;} break;
        default : break;
    }
}

//此处的轮子控制代码仅用于麦克纳姆伦，仅用于控制方向，不用于控制速度，后面有专门的函数封装
//轮子为ABAB

void Forward(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
    Dir1_On;
    Dir2_On;
    Dir3_On;
    Dir4_On;
}

void Backward(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
    Dir1_Off;
    Dir2_Off;
    Dir3_Off;
    Dir4_Off;
}

void Left(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
    Dir1_Off;
    Dir2_On;
    Dir3_On;
    Dir4_Off;
}

void Right(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
    Dir1_On;
    Dir2_Off;
    Dir3_Off;
    Dir4_On;
}

void Turn_left(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
    Dir1_Off;
    Dir2_On;
    Dir3_Off;
    Dir4_On;
}

void Turn_right(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
    Dir1_On;
    Dir2_Off;
    Dir3_On;
    Dir4_Off;
}

//接下来是传入速度和控制速度的函数封装，需要调用这些函数来改变速度什么的

/* 在这里0x01 : 前进
 * 0x02 : 后退
 * 0x03 : 向左平移
 * 0x04 : 向右平移
 * 0x05 : 左转
 * 0x06 : 右转
 *
*/
void Control_Mode(uint32_t PWM_Num,uint32_t Hz,uint8_t state) {
    if (state == 0x01) {
        Forward();
        PWM_Set(PWM_Num,1,Hz);
        PWM_Set(PWM_Num,2,Hz);
        PWM_Set(PWM_Num,3,Hz);
        PWM_Set(PWM_Num,4,Hz);
    }
    else if (state == 0x02) {
        Backward();
        PWM_Set(PWM_Num,1,Hz);
        PWM_Set(PWM_Num,2,Hz);
        PWM_Set(PWM_Num,3,Hz);
        PWM_Set(PWM_Num,4,Hz);
    }
    else if (state == 0x03) {
        Left();
        PWM_Set(PWM_Num,1,Hz);
        PWM_Set(PWM_Num,2,Hz);
        PWM_Set(PWM_Num,3,Hz);
        PWM_Set(PWM_Num,4,Hz);
    }
    else if (state == 0x04) {
        Right();
        PWM_Set(PWM_Num,1,Hz);
        PWM_Set(PWM_Num,2,Hz);
        PWM_Set(PWM_Num,3,Hz);
        PWM_Set(PWM_Num,4,Hz);
    }
    else if (state == 0x05) {
        Turn_left();
        PWM_Set(PWM_Num,1,Hz);
        PWM_Set(PWM_Num,2,Hz);
        PWM_Set(PWM_Num,3,Hz);
        PWM_Set(PWM_Num,4,Hz);
    }
    else if (state == 0x06) {
        Turn_right();
        PWM_Set(PWM_Num,1,Hz);
        PWM_Set(PWM_Num,2,Hz);
        PWM_Set(PWM_Num,3,Hz);
        PWM_Set(PWM_Num,4,Hz);
    }
}