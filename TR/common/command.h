#ifndef COMMAND_H
#define COMMAND_H

#pragma once
#include <stdint.h>

struct RobotCommandPacket {
    uint8_t  header;
    int8_t   lx;
    int8_t   ly;
    int8_t   rx;
    int8_t   ry;
    uint8_t  lt;
    uint8_t  rt;
    uint16_t buttons;
    uint8_t  checksum;
} __attribute__((packed));

enum RobotButtonMask : uint16_t {
    BTN_A          = 1u << 0,
    BTN_B          = 1u << 1,
    BTN_X          = 1u << 2,
    BTN_Y          = 1u << 3,
    BTN_LB         = 1u << 4,
    BTN_RB         = 1u << 5,
    BTN_DPAD_UP    = 1u << 6,
    BTN_DPAD_DOWN  = 1u << 7,
    BTN_DPAD_LEFT  = 1u << 8,
    BTN_DPAD_RIGHT = 1u << 9,
    BTN_L_STICK    = 1u << 10,
    BTN_R_STICK    = 1u << 11,
    BTN_VIEW       = 1u << 12,
    BTN_MENU       = 1u << 13,
    BTN_SHARE      = 1u << 14,
    BTN_XBOX       = 1u << 15,
};

static inline int8_t floatToAxis(float v) {
    if (v > 1.0f)  v = 1.0f;
    if (v < -1.0f) v = -1.0f;
    return static_cast<int8_t>(lroundf(v * 127.0f));
}

static inline uint8_t floatToTrigger(float v) {
    if (v > 1.0f) v = 1.0f;
    if (v < 0.0f) v = 0.0f;
    return static_cast<uint8_t>(lroundf(v * 255.0f));
}

static inline uint8_t calcRobotChecksum(const RobotCommandPacket& pkt) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(&pkt);
    uint8_t xorSum = 0;
    for (size_t i = 1; i <= 8; ++i) {
        xorSum ^= raw[i];
    }
    return xorSum;
}

static inline bool verifyRobotPacket(const RobotCommandPacket& pkt) {
    if (pkt.header != 0xAA) return false;
    return pkt.checksum == calcRobotChecksum(pkt);
}

#endif