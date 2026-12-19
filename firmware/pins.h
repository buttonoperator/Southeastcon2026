// Robot pin map, wiring Rev C (2026-12-18). Teensy 4.1.
// Arrays are in motor order: M1 front left, M2 rear left, M3 front right, M4 rear right.
#pragma once
#include <Arduino.h>

const char *const MOTOR_NAME[4] = {"M1 front left", "M2 rear left", "M3 front right", "M4 rear right"};
const uint8_t PIN_PWM[4]   = {6, 9, 36, 37};
const uint8_t PIN_DIR[4]   = {8, 10, 35, 38};
const uint8_t PIN_ENC_A[4] = {2, 4, 0, 30};   // 3.3 V side of U3 only
const uint8_t PIN_ENC_B[4] = {3, 33, 1, 31};

const uint8_t PIN_SERVO_RED = 22, PIN_SERVO_BLUE = 23, PIN_SERVO_FLAG = 28;
const uint8_t PIN_XSHUT_RED = 14, PIN_XSHUT_BLUE = 15;   // open drain, never drive high
const uint8_t PIN_IMU_RST = 20, PIN_IMU_INT = 21;
const uint8_t PIN_START = 26;      // button to GND
const uint8_t PIN_VBAT  = 41;      // A17, 33 k over 10 k divider

const float PWM_HZ = 18000;        // MDD10A limit is 20 kHz
const float COUNTS_PER_REV = 700;  // DFRobot figure. Replace with the measured value.
const float VBAT_PER_VOLT = (33.0f + 10.0f) / 10.0f;
