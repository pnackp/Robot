#include <f_arm/f_arm.h>

void front_arm_init(){
    pinMode(YAXIS_ARM_L, OUTPUT);
    pinMode(YAXIS_ARM_R, OUTPUT);
    
    analogWrite(YAXIS_ARM_R, 0); analogWrite(YAXIS_ARM_L , 0);
    return;
}

void f_hand_open(){
    digitalWrite(HAND , HIGH);
    return;
}

void f_hand_close(){
    digitalWrite(HAND , LOW);
    return;
}