#pragma once

#include <Arduino.h>
#include <ESP32Servo.h>

namespace feeder {

enum class FeederState {
  Standby,
  Feeding,
  MovingLeft,
  MovingRight,
  Stopped
};

class ServoFeeder {
 public:
  void begin();
  void update();

  void feed();
  void moveLeft();
  void moveRight();
  void stop();

  int angle() const;
  bool isMoving() const;
  bool isAttached() const;
  FeederState state() const;
  const char* stateName() const;

 private:
  void moveTo(int target, FeederState state);

  Servo servo_;
  int angle_ = 20;
  int target_ = 20;
  FeederState state_ = FeederState::Standby;
  uint32_t lastStepAt_ = 0;
  bool attached_ = false;
};

}  // namespace feeder
