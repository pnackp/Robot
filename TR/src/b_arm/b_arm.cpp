#include <b_arm/b_arm.h>

void back_arm_init(){
    pinMode(B_HAND, OUTPUT);    
    digitalWrite(B_HAND , LOW);
    return;
}

void b_hand_open(){
    digitalWrite(B_HAND , HIGH);
    return;
}

void b_hand_close(){
    digitalWrite(B_HAND , LOW);
    return;
}