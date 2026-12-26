#include "feed_scheduler.h"

namespace feeder {

void FeedScheduler::begin(RtcClock* clock, ServoFeeder* feeder) {
  clock_ = clock;
  feeder_ = feeder;
  addSchedule(7, 0);
  addSchedule(16, 0);
}

void FeedScheduler::update() {
  if (clock_ == nullptr || feeder_ == nullptr) return;
  if (millis() - lastCheckAt_ < 1000) return;
  lastCheckAt_ = millis();

  DateTime now;
  if (!clock_->getTime(now)) return;

  if (now.day != lastDay_) {
    lastDay_ = now.day;
    for (uint8_t i = 0; i < scheduleCount_; ++i) schedules_[i].fedToday = false;
  }

  for (uint8_t i = 0; i < scheduleCount_; ++i) {
    auto& item = schedules_[i];
    if (item.enabled && !item.fedToday && item.hour == now.hour && item.minute == now.minute) {
      item.fedToday = true;
      feeder_->feed();
      Serial.printf("[FEED] Pakan otomatis jam %02u:%02u\n", item.hour, item.minute);
    }
  }
}

bool FeedScheduler::addSchedule(uint8_t hour, uint8_t minute) {
  if (hour > 23 || minute > 59 || scheduleCount_ >= MAX_SCHEDULES) return false;

  for (uint8_t i = 0; i < scheduleCount_; ++i) {
    if (schedules_[i].hour == hour && schedules_[i].minute == minute) {
      schedules_[i].enabled = true;
      return true;
    }
  }

  schedules_[scheduleCount_++] = {hour, minute, true, false};
  return true;
}

void FeedScheduler::clearSchedules() {
  scheduleCount_ = 0;
}

const FeedSchedule* FeedScheduler::schedules() const {
  return schedules_;
}

uint8_t FeedScheduler::scheduleCount() const {
  return scheduleCount_;
}

}  // namespace feeder
