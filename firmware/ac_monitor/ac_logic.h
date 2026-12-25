// What the AC monitor decides: whether the air conditioner is running, for how long, and whether it
// cools as it should. It uses no Arduino code, so it can also be tested on a computer. Times are
// millis(), and only differences are used, so it does not matter that they start again after 49 days.
#pragma once
#include <stdint.h>

namespace ac {

constexpr uint32_t kMinute = 60000;
constexpr int16_t kStartsAt = 30;                  // tenths of a degree: air this much colder means it runs
constexpr int16_t kStopsAt = 15;                   // less than this means the compressor stands still
constexpr uint32_t kPauseTime = 20 * kMinute;      // an ordinary AC's compressor pauses for less than this
constexpr uint32_t kFlapClosedTime = 1 * kMinute;  // a swinging flap comes near its magnet for a moment only
constexpr uint32_t kLostTime = 10 * kMinute;       // no answer from a probe for this long

struct Limits {
  int16_t leastCooling, high;  // tenths of a degree
  uint32_t delayMs;
};

// One temperature probe.
class Probe {
 public:
  void read(int16_t t, uint32_t now) {
    temperature_ = t;
    answeredAt_ = now;
    good_ = true;
    lost_ = false;
  }
  // Call this instead when the probe did not answer. One that never answered is lost as well.
  void missed(uint32_t now) {
    good_ = false;
    if (now - answeredAt_ >= kLostTime) lost_ = true;
  }
  bool good() const { return good_; }  // it answered the last time
  bool lost() const { return lost_; }
  int16_t temperature() const { return temperature_; }

 private:
  bool good_ = false, lost_ = false;
  int16_t temperature_ = 0;
  uint32_t answeredAt_ = 0;
};

// The contact at the air flap, which is optional: it counts only once it has been seen closed.
class Flap {
 public:
  void read(bool closed, uint32_t now) {
    if (!closed) {
      closed_ = false;
      if (fitted_) open_ = true;
      return;
    }
    if (!closed_) closedSince_ = now;
    closed_ = true;
    if (now - closedSince_ < kFlapClosedTime) return;
    fitted_ = true;
    open_ = false;
  }
  bool fitted() const { return fitted_; }
  bool open() const { return open_; }

 private:
  bool fitted_ = false, open_ = false, closed_ = false;
  uint32_t closedSince_ = 0;
};

// The air conditioner. With the flap contact it is known to run even when it does not cool at all.
// Without it, only cold air shows that it runs, so a complete failure looks like an AC that is off.
class Unit {
 public:
  // Call this after each reading of the flap.
  void flap(const Flap& flap, uint32_t now) {
    if (!flap.fitted()) return;
    // From now on the contact decides, and a run that was only guessed from the air ends.
    if (!byFlap_) stop();
    byFlap_ = true;
    if (flap.open() && !running_) start(now);
    if (!flap.open() && running_) {
      lastedMs_ = now - startedAt_;
      stop();
    }
    if (running_) lastedMs_ = now - startedAt_;
  }

  // Call this after each reading of both probes.
  void air(int16_t in, int16_t out, uint32_t now, const Limits& limits) {
    const int16_t cooling = static_cast<int16_t>(in - out);
    if (!byFlap_) guess(cooling, now);
    if (running_ && cooling >= limits.leastCooling) everGood_ = true;

    // Weak cooling matters only while the room is still warm: near the set temperature an inverter
    // AC slows down, and an ordinary one switches its compressor off.
    // Without the contact, a run that has cooled well is never called weak later on, because the
    // air also warms up slowly after the AC has been switched off.
    const bool weak = running_ && cooling < limits.leastCooling && in > limits.high && (byFlap_ || !everGood_);
    if (!weak) {
      weak_ = alarm_ = false;
      return;
    }
    if (!weak_) weakSince_ = now;
    weak_ = true;
    alarm_ = now - weakSince_ >= limits.delayMs;
  }

  bool running() const { return running_; }
  bool alarm() const { return alarm_; }
  // The present run, or else the last one.
  bool everRan() const { return everRan_; }
  uint32_t runMinutes() const { return lastedMs_ / kMinute; }

 private:
  void guess(int16_t cooling, uint32_t now) {
    if (!running_) {
      // Twice in a row, so that one odd reading does not count.
      if (cooling < kStartsAt) {
        coldOnce_ = false;
      } else if (!coldOnce_) {
        coldOnce_ = true;
        coldSince_ = now;
      } else {
        start(coldSince_);
      }
      if (!running_) return;
    }
    if (cooling >= kStopsAt) {
      lastCold_ = now;
      lastedMs_ = now - startedAt_;
    } else if (now - lastCold_ >= kPauseTime) {
      stop();
    }
  }
  void start(uint32_t since) {
    running_ = everRan_ = true;
    everGood_ = weak_ = alarm_ = false;
    startedAt_ = lastCold_ = since;
    lastedMs_ = 0;
  }
  void stop() { running_ = coldOnce_ = weak_ = alarm_ = false; }

  bool byFlap_ = false, running_ = false, everRan_ = false, everGood_ = false;
  bool coldOnce_ = false, weak_ = false, alarm_ = false;
  uint32_t coldSince_ = 0, startedAt_ = 0, lastCold_ = 0, weakSince_ = 0, lastedMs_ = 0;
};

// Raw DS18B20 reading (sixteenths of a degree) to tenths, rounded.
inline int16_t tenths(int16_t raw) {
  const int32_t scaled = static_cast<int32_t>(raw) * 10;
  return static_cast<int16_t>((scaled + (scaled < 0 ? -8 : 8)) / 16);
}

}  // namespace ac
