#include "status_led.h"

#include "config.h"

namespace feeder {

void StatusLed::begin() {
  pinMode(config::STATUS_LED_PIN, OUTPUT);
  write(false);
}

void StatusLed::update() {
  const uint32_t now = millis();

  if (state_ == LedState::Off) {
    write(false);
    return;
  }

  if (state_ == LedState::Idle) {
    write(false);
    return;
  }

  const uint32_t interval = state_ == LedState::Feeding ? 250 : 100;
  if (now - lastToggleAt_ >= interval) {
    lastToggleAt_ = now;
    write(!isLit_);
  }
}

void StatusLed::setState(LedState state) {
  state_ = state;
  lastToggleAt_ = millis();
  if (state_ == LedState::Off || state_ == LedState::Idle) write(false);
}

LedState StatusLed::state() const {
  return state_;
}

bool StatusLed::isLit() const {
  return isLit_;
}

void StatusLed::write(bool on) {
  isLit_ = on;
  const bool level = config::STATUS_LED_ACTIVE_LOW ? !on : on;
  digitalWrite(config::STATUS_LED_PIN, level ? HIGH : LOW);
}

}  // namespace feeder
