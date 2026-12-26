#pragma once

#include <Arduino.h>

namespace feeder {

struct DateTime {
  uint16_t year = 2026;
  uint8_t month = 1;
  uint8_t day = 1;
  uint8_t hour = 0;
  uint8_t minute = 0;
  uint8_t second = 0;

  String timeString() const;
  String dateString() const;
};

class RtcClock {
 public:
  bool begin(int sda = 6, int scl = 7);
  bool isConnected() const;
  bool getTime(DateTime& dt);
  bool setTime(const DateTime& dt);

 private:
  static constexpr uint8_t DS3231_ADDR = 0x68;

  static uint8_t bcdToDec(uint8_t val);
  static uint8_t decToBcd(uint8_t val);

  bool connected_ = false;
};

}  // namespace feeder
