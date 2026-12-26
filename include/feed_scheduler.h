#pragma once

#include <Arduino.h>
#include "rtc_clock.h"
#include "servo_feeder.h"

namespace feeder {

struct FeedSchedule {
  uint8_t hour = 8;
  uint8_t minute = 0;
  bool enabled = true;
  bool fedToday = false;
};

class FeedScheduler {
 public:
  static constexpr uint8_t MAX_SCHEDULES = 5;

  void begin(RtcClock* clock, ServoFeeder* feeder);
  void update();

  bool addSchedule(uint8_t hour, uint8_t minute);
  void clearSchedules();
  const FeedSchedule* schedules() const;
  uint8_t scheduleCount() const;

 private:
  RtcClock* clock_ = nullptr;
  ServoFeeder* feeder_ = nullptr;
  FeedSchedule schedules_[MAX_SCHEDULES];
  uint8_t scheduleCount_ = 0;
  uint8_t lastDay_ = 0;
  uint32_t lastCheckAt_ = 0;
};

}  // namespace feeder
