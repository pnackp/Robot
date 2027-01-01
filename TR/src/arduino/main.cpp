#include <Arduino.h>
#include <common/command.h>

RobotCommandPacket rxPkt;

void setup() {
    Serial.begin(115200);
    //Serial1.begin();
    return;
}

void loop() {

    while(Serial1.available() > 0 && Serial1.peek() != 0xAA) {
        Serial1.read();
    }

    if (Serial1.available() >= (int)sizeof(RobotCommandPacket)) {

        uint8_t buffer[sizeof(RobotCommandPacket)];
        Serial1.readBytes(buffer, sizeof(RobotCommandPacket));

        RobotCommandPacket temp;

        memcpy(&rxPkt, buffer, sizeof(RobotCommandPacket));

        if (verifyRobotPacket(temp)) {
            rxPkt = temp;
        }
        
    }

    delay(100);
    return;
}