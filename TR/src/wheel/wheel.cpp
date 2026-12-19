#include <wheel/wheel.h>

static float curr_TL = 0.0f;
static float curr_TR = 0.0f;
static float curr_BL = 0.0f;
static float curr_BR = 0.0f;

const float ACCEL_STEP = 0.08f; 
const float DECEL_STEP = 0.04f; 

float ramp_speed(float current, float target) {
    float diff = target - current;
    
    bool is_slowing_down = (fabs(target) < fabs(current)) || ((target * current) < 0.0f);
    float step = is_slowing_down ? DECEL_STEP : ACCEL_STEP;

    if (fabs(diff) <= step) {
        return target;
    }

    return current + (diff > 0.0f ? step : -step);
}

void set_motor_speed(uint8_t pin_R, uint8_t pin_L, float speed) {
    speed = constrain(speed, -1.0f, 1.0f);
    
    int pwm_val = (int)(fabs(speed) * 255.0f);

    if (speed > 0.0f) {
        analogWrite(pin_R, pwm_val);
        analogWrite(pin_L, 0);
    } else if (speed < 0.0f) {
        analogWrite(pin_R, 0);
        analogWrite(pin_L, pwm_val);
    } else {
        analogWrite(pin_R, 0);
        analogWrite(pin_L, 0);
    }

    return;
}

void motor_init() {
    pinMode(W_TL_R, OUTPUT);
    pinMode(W_TL_L, OUTPUT);
    pinMode(W_TR_R, OUTPUT);
    pinMode(W_TR_L, OUTPUT);
    pinMode(W_BL_R, OUTPUT);
    pinMode(W_BL_L, OUTPUT);
    pinMode(W_BR_R, OUTPUT);
    pinMode(W_BR_L, OUTPUT);
    
    analogWrite(W_TL_R, 0); analogWrite(W_TL_L, 0);
    analogWrite(W_TR_R, 0); analogWrite(W_TR_L, 0);
    analogWrite(W_BL_R, 0); analogWrite(W_BL_L, 0);
    analogWrite(W_BR_R, 0); analogWrite(W_BR_L, 0);
    return;
}

void motor_move_direction(float *move_directionV2, float rot) {
    float x = move_directionV2[0];     
    float y = move_directionV2[1];      
    
    float target_TL = y + x + rot; 
    float target_TR = y - x - rot; 
    float target_BL = y - x + rot; 
    float target_BR = y + x - rot; 

    float max_val = max(max(fabs(target_TL), fabs(target_TR)), max(fabs(target_BL), fabs(target_BR)));

    if (max_val > 1.0f) {
        target_TL /= max_val;
        target_TR /= max_val;
        target_BL /= max_val;
        target_BR /= max_val;
    }

    curr_TL = ramp_speed(curr_TL, target_TL);
    curr_TR = ramp_speed(curr_TR, target_TR);
    curr_BL = ramp_speed(curr_BL, target_BL);
    curr_BR = ramp_speed(curr_BR, target_BR);

    set_motor_speed(W_TL_R, W_TL_L, curr_TL);
    set_motor_speed(W_TR_R, W_TR_L, curr_TR);
    set_motor_speed(W_BL_R, W_BL_L, curr_BL);
    set_motor_speed(W_BR_R, W_BR_L, curr_BR);

    return;
}