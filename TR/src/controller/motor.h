#ifndef MOTOR_H
#define MOTOR_H

#define W_TL_R 1 
#define W_TL_L 2

#define W_TR_R 4
#define W_TR_L 5

#define W_BL_R 6
#define W_BL_L 7

#define W_BR_L 8
#define W_BR_R 9

#pragma once

#include <Arduino.h>

void motor_init();
void motor_move_direction(float *move_directionV2 , float rotation_direction_x);

#endif