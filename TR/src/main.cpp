#include <Arduino.h>
#include <BLEGamepadClient.h>
#include <wheel/wheel.h>

XboxController controller;

void setup(void) {
  Serial.begin(115200);
  controller.begin();
  motor_init();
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

  motor_move_direction(move_dir, state.rightStickX);

  delay(20); 
  return;
}
