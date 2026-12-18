#include <Arduino.h>
#include <BLEGamepadClient.h>
#include <controller/motor.h>

XboxController controller;

void setup(void) {
  Serial.begin(115200);
  controller.begin();
  motor_init();
  return;
}

void loop() {
  delay(20); 
  return;
}
