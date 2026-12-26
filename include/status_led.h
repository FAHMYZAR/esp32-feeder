#pragma once

#include <Arduino.h>

namespace feeder {

enum class LedState {
  Off,
  Idle,
  Feeding,
  Error
};

class StatusLed {
 public:
  void begin();
  void update();
  void setState(LedState state);
  LedState state() const;
  bool isLit() const;

 private:
  void write(bool on);

  LedState state_ = LedState::Idle;
  bool isLit_ = false;
  uint32_t lastToggleAt_ = 0;
};

}  // namespace feeder
