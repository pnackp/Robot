#ifndef F_ARM_H
#define F_ARM_H

#pragma once

#include <Arduino.h>

#define YAXIS_ARM_L 10
#define YAXIS_ARM_R 11

#define HAND 48

void front_arm_init();

void f_hand_close();
void f_hand_open();

#endif