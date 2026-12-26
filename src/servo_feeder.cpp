#include "servo_feeder.h"

#include "config.h"

namespace feeder {

void ServoFeeder::begin() {
  angle_ = config::SERVO_LEFT_ANGLE;
  target_ = config::SERVO_LEFT_ANGLE;
  servo_.setPeriodHertz(50);
  attached_ = (servo_.attach(config::SERVO_PIN, config::SERVO_MIN_PULSE_US, config::SERVO_MAX_PULSE_US) >= 0);
  servo_.write(angle_);
  Serial.printf("[SERVO] Attach GPIO%u: %s\n", config::SERVO_PIN, attached_ ? "BERHASIL" : "GAGAL");
}

void ServoFeeder::update() {
  if (angle_ == target_) {
    if (state_ == FeederState::Feeding && angle_ == config::SERVO_RIGHT_ANGLE) {
      target_ = config::SERVO_LEFT_ANGLE;
      return;
    }
    state_ = FeederState::Standby;
    return;
  }

  if (millis() - lastStepAt_ < config::SERVO_STEP_INTERVAL_MS) return;
  lastStepAt_ = millis();

  angle_ += angle_ < target_ ? 1 : -1;
  servo_.write(angle_);
}

void ServoFeeder::feed() {
  Serial.println("[SERVO] Feed dipanggil -> gerak ke 160 lalu 20");
  moveTo(config::SERVO_RIGHT_ANGLE, FeederState::Feeding);
}

void ServoFeeder::moveLeft() {
  moveTo(config::SERVO_LEFT_ANGLE, FeederState::MovingLeft);
}

void ServoFeeder::moveRight() {
  moveTo(config::SERVO_RIGHT_ANGLE, FeederState::MovingRight);
}

void ServoFeeder::stop() {
  target_ = angle_;
  state_ = FeederState::Stopped;
}

int ServoFeeder::angle() const {
  return angle_;
}

bool ServoFeeder::isMoving() const {
  return angle_ != target_;
}

bool ServoFeeder::isAttached() const {
  return attached_;
}

FeederState ServoFeeder::state() const {
  return state_;
}

const char* ServoFeeder::stateName() const {
  switch (state_) {
    case FeederState::Standby: return "Standby";
    case FeederState::Feeding: return "Beri Pakan";
    case FeederState::MovingLeft: return "Kiri";
    case FeederState::MovingRight: return "Kanan";
    case FeederState::Stopped: return "Stop";
  }
  return "-";
}

void ServoFeeder::moveTo(int target, FeederState state) {
  target_ = target;
  state_ = state;
}

}  // namespace feeder
