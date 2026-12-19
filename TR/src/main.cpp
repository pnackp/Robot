#include <Arduino.h>
#include <BLEGamepadClient.h>
#include <wheel/wheel.h>
#include <f_arm/f_arm.h>
#include <b_arm/b_arm.h>

XboxController controller;

void setup(void) {
  Serial.begin(115200);
  controller.begin();
  motor_init();
  front_arm_init();
  back_arm_init();
  return;
}

void loop() {

  if (!controller.isConnected()) 
  {
    delay(20);
    return;
  }

  XboxControlsState state;
  controller.read(&state);

  float move_dir[2] = {0};

  move_dir[0] = state.leftStickX;
  move_dir[1] = state.leftStickY;

  if (state.dpadDown) {
    move_dir[1] = -1.0f;
  } else if (state.dpadUp) {
    move_dir[1] = 1.0f;
  }

  if (state.dpadLeft) {
    move_dir[0] = -1.0f;
  } else if (state.dpadRight) {
    move_dir[0] = 1.0f;
  }

  if (state.buttonX) {
    f_hand_close();
  }else if (state.buttonY) {
    f_hand_open();
  }

  if (state.buttonB) {
    b_hand_close();
  }else if (state.buttonA) {
    b_hand_open();
  }

  motor_move_direction(move_dir, state.rightStickX);

  delay(20); 
  return;
}
