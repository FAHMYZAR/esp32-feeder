#pragma once

#include <Arduino.h>

namespace feeder::config {

constexpr char AP_SSID[] = "esp32-ku";
constexpr char AP_PASSWORD[] = "123456711";
constexpr uint8_t AP_CHANNEL = 6;
constexpr uint8_t AP_MAX_CLIENTS = 2;
constexpr uint16_t WEB_PORT = 80;
constexpr uint16_t DNS_PORT = 53;

constexpr uint8_t SERVO_PIN = 4;
constexpr int SERVO_LEFT_ANGLE = 20;
constexpr int SERVO_RIGHT_ANGLE = 160;
constexpr int SERVO_MIN_PULSE_US = 500;
constexpr int SERVO_MAX_PULSE_US = 2500;
constexpr uint16_t SERVO_STEP_INTERVAL_MS = 15;

constexpr uint8_t STATUS_LED_PIN = 8;
constexpr bool STATUS_LED_ACTIVE_LOW = true;

constexpr size_t MAX_LOG_ENTRIES = 30;

}  // namespace feeder::config
