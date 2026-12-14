#pragma once

#include <cstdint>

namespace dt::config {

// 1. ESP32 PINOUT
constexpr uint8_t PIN_STBY = 33;

// Front-Left (FL)
constexpr uint8_t PIN_PWM_FL = 23;
constexpr uint8_t PIN_IN1_FL = 21;
constexpr uint8_t PIN_IN2_FL = 22;
constexpr bool INV_FL = false;

// Front-Right (FR)
constexpr uint8_t PIN_PWM_FR = 17;
constexpr uint8_t PIN_IN1_FR = 4;
constexpr uint8_t PIN_IN2_FR = 16;
constexpr bool INV_FR = true;

// Rear-Left (RL)
constexpr uint8_t PIN_PWM_RL = 5;
constexpr uint8_t PIN_IN1_RL = 19;
constexpr uint8_t PIN_IN2_RL = 18;
constexpr bool INV_RL = false;

// Rear-Right (RR)
constexpr uint8_t PIN_PWM_RR = 25;
constexpr uint8_t PIN_IN1_RR = 27;
constexpr uint8_t PIN_IN2_RR = 26;
constexpr bool INV_RR = true;

// 2. ACCESS POINT
constexpr const char* SSID = "MecanumRover_AP";
constexpr const char* PASS = "mcrover123";
constexpr uint16_t UDP_PORT = 4210;

} // namespace ?