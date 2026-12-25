// What the call button decides, without any Arduino code, so that it is tested on a computer:
// tests/run.sh
#pragma once
#include <stdint.h>

// Makes single presses out of what the pin says.
class PressFinder {
 public:
  explicit PressFinder(uint32_t onePressMs) : onePressMs_(onePressMs) {}

  // latched: the pin was down at some time since the last look. down: it is down now.
  bool look(bool latched, bool down, uint32_t now) {
    const bool wasDown = down_;
    down_ = down;
    if (wasDown || !(latched || down)) return false;
    if (any_ && now - lastAt_ < onePressMs_) return false;
    any_ = true;
    lastAt_ = now;
    return true;
  }

 private:
  uint32_t onePressMs_;
  bool down_ = false, any_ = false;
  uint32_t lastAt_ = 0;
};

// Remembers whether somebody is calling, and what the receiver has been told about it.
class Call {
 public:
  void press(uint32_t now) {
    calling_ = waiting_ = true;
    pressedAt_ = now;
    presses_++;
  }
  // A call ends by itself. There is no way to take it back at the button, so that nobody who holds
  // it down too long cancels their own call.
  void tick(uint32_t now, uint32_t holdMs) {
    if (calling_ && now - pressedAt_ >= holdMs) calling_ = waiting_ = false;
  }

  bool calling() const { return calling_; }
  bool waiting() const { return waiting_; }  // for the receiver to take the last press
  uint32_t presses() const { return presses_; }
  bool due() const { return calling_ != toldCalling_ || presses_ != toldPresses_; }

  // A report is on its way. A press that comes while it is being sent is told with the next one.
  void sending() {
    sentCalling_ = calling_;
    sentPresses_ = presses_;
  }
  // Returns true if this was the first time that the receiver heard of the last press.
  bool sent(bool heard) {
    if (!heard) return false;
    toldCalling_ = sentCalling_;
    toldPresses_ = sentPresses_;
    if (!waiting_ || sentPresses_ != presses_) return false;
    waiting_ = false;
    return true;
  }

 private:
  bool calling_ = false, sentCalling_ = false, toldCalling_ = false;
  bool waiting_ = false;
  uint32_t presses_ = 0, sentPresses_ = 0, toldPresses_ = 0;
  uint32_t pressedAt_ = 0;
};
