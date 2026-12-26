#include "rtc_clock.h"

#include <Wire.h>

namespace feeder {

bool RtcClock::begin(int sda, int scl) {
  Wire.begin(sda, scl);
  Wire.beginTransmission(DS3231_ADDR);
  connected_ = Wire.endTransmission() == 0;
  return connected_;
}

bool RtcClock::isConnected() const {
  return connected_;
}

bool RtcClock::getTime(DateTime& dt) {
  if (!connected_) return false;

  Wire.beginTransmission(DS3231_ADDR);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0 || Wire.requestFrom(DS3231_ADDR, static_cast<uint8_t>(7)) != 7) {
    return false;
  }

  const uint8_t seconds = Wire.read();
  const uint8_t minutes = Wire.read();
  const uint8_t hours = Wire.read();
  Wire.read();
  dt.day = bcdToDec(Wire.read());
  dt.month = bcdToDec(Wire.read());
  dt.year = 2000 + bcdToDec(Wire.read());
  dt.second = bcdToDec(seconds & 0x7F);
  dt.minute = bcdToDec(minutes & 0x7F);
  dt.hour = bcdToDec(hours & 0x3F);
  return true;
}

bool RtcClock::setTime(const DateTime& dt) {
  if (!connected_ || dt.year < 2000 || dt.year > 2099) return false;

  Wire.beginTransmission(DS3231_ADDR);
  Wire.write(0x00);
  Wire.write(decToBcd(dt.second));
  Wire.write(decToBcd(dt.minute));
  Wire.write(decToBcd(dt.hour));
  Wire.write(1);
  Wire.write(decToBcd(dt.day));
  Wire.write(decToBcd(dt.month));
  Wire.write(decToBcd(dt.year - 2000));
  return Wire.endTransmission() == 0;
}

String DateTime::timeString() const {
  char value[16];
  snprintf(value, sizeof(value), "%02u:%02u:%02u",
           static_cast<unsigned>(hour), static_cast<unsigned>(minute), static_cast<unsigned>(second));
  return value;
}

String DateTime::dateString() const {
  char value[16];
  snprintf(value, sizeof(value), "%04u-%02u-%02u",
           static_cast<unsigned>(year), static_cast<unsigned>(month), static_cast<unsigned>(day));
  return value;
}

uint8_t RtcClock::bcdToDec(uint8_t value) {
  return ((value >> 4) * 10) + (value & 0x0F);
}

uint8_t RtcClock::decToBcd(uint8_t value) {
  return ((value / 10) << 4) | (value % 10);
}

}  // namespace feeder
