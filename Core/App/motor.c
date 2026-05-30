//
// Created by 34343 on 2026/5/10.
//

//这段代码用于普通胶轮控制


#include "Control.h"

void Motor_Init(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
}

void Motor_On(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
    Dir1_On;
    Dir2_On;
    Dir3_On;
    Dir4_On;
}

void Motor_Back(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
    Dir1_Off;
    Dir2_Off;
    Dir3_Off;
    Dir4_Off;
}

void Motor_Turn_Left(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
    Dir1_On;
    Dir2_On;
    Dir3_On;
    Dir4_On;
}

void Motor_Turn_Right(void) {
    En1_On;
    En2_On;
    En3_On;
    En4_On;
    Dir1_On;
    Dir2_On;
    Dir3_On;
    Dir4_On;
}

void Motor_SetState(uint8_t *Mode,uint32_t PWM_Num,uint32_t Hz) {
    if (*Mode == 0x01) {
        Motor_On();
        PWM_Set(PWM_Num,1,Hz);
        PWM_Set(PWM_Num,2,Hz);
        PWM_Set(PWM_Num,3,Hz);
        PWM_Set(PWM_Num,4,Hz);
    } else if (*Mode == 0x02) {
        Motor_Back();
        PWM_Set(PWM_Num,1,Hz);
        PWM_Set(PWM_Num,2,Hz);
        PWM_Set(PWM_Num,3,Hz);
        PWM_Set(PWM_Num,4,Hz);
    } else if (*Mode == 0x03) {
        Motor_Turn_Left();
        PWM_Set(PWM_Num,1,Hz/4);
        PWM_Set(PWM_Num,2,Hz+200);
        PWM_Set(PWM_Num,3,Hz/4);
        PWM_Set(PWM_Num,4,Hz+200);
    } else if (*Mode == 0x04) {
        Motor_Turn_Right();
        PWM_Set(PWM_Num,1,Hz+200);
        PWM_Set(PWM_Num,2,Hz/4);
        PWM_Set(PWM_Num,3,Hz+200);
        PWM_Set(PWM_Num,4,Hz/4);
    }
}
