#include <Arduino.h>
#include <BLEGamepadClient.h>
#include <common/command.h>

XboxController controller;

RobotCommandPacket buildRobotPacket(const XboxControlsState& state) {
    RobotCommandPacket pkt = {};
    pkt.header = 0xAA;

    pkt.lx = floatToAxis(state.leftStickX);
    pkt.ly = floatToAxis(state.leftStickY);
    pkt.rx = floatToAxis(state.rightStickX);
    pkt.ry = floatToAxis(state.rightStickY);
    pkt.lt = floatToTrigger(state.leftTrigger);
    pkt.rt = floatToTrigger(state.rightTrigger);

    uint16_t btns = 0;
    if (state.buttonA)          btns |= BTN_A;
    if (state.buttonB)          btns |= BTN_B;
    if (state.buttonX)          btns |= BTN_X;
    if (state.buttonY)          btns |= BTN_Y;
    if (state.leftBumper)       btns |= BTN_LB;
    if (state.rightBumper)      btns |= BTN_RB;
    if (state.dpadUp)           btns |= BTN_DPAD_UP;
    if (state.dpadDown)         btns |= BTN_DPAD_DOWN;
    if (state.dpadLeft)         btns |= BTN_DPAD_LEFT;
    if (state.dpadRight)        btns |= BTN_DPAD_RIGHT;
    if (state.leftStickButton)  btns |= BTN_L_STICK;
    if (state.rightStickButton) btns |= BTN_R_STICK;
    if (state.viewButton)       btns |= BTN_VIEW;
    if (state.menuButton)       btns |= BTN_MENU;
    if (state.shareButton)      btns |= BTN_SHARE;
    if (state.xboxButton)       btns |= BTN_XBOX;

    pkt.buttons = btns;
    pkt.checksum = calcRobotChecksum(pkt);

    return pkt;
}

void onValueChanged(const XboxControlsState &s) {
    RobotCommandPacket pkt = buildRobotPacket(s);
    Serial1.write((uint8_t*)(&pkt), sizeof(pkt));
    return;
}

void setup() {
    Serial.begin(115200);
    Serial1.begin(115200, SERIAL_8N1, 16, 17);
    controller.begin();
    controller.onValueChanged(onValueChanged);
}

void loop() {
    delay(100);
    return;
}