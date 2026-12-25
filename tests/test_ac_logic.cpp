// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include "../firmware/ac_monitor/ac_logic.h"

using namespace ac;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static const Limits limits = {80, 270, 20 * kMinute};

// A clock, a flap and an air conditioner: the flap is read every 2 s and the air every 2 minutes.
struct Bench {
  Unit unit;
  Flap flap;
  uint32_t now;
  bool closed = false;  // what the contact says; never closed when there is none
  explicit Bench(uint32_t start = 0) : now(start) {}
  void hold(int16_t in, int16_t cooling, int minutes) {
    for (int s = 0; s < minutes * 60; s += 2) {
      flap.read(closed, now);
      unit.flap(flap, now);
      if (s % 120 == 0) unit.air(in, in - cooling, now, limits);
      now += 2000;
    }
  }
};

int main() {
  // DS18B20 numbers from its data sheet
  CHECK(tenths(0x0191) == 251);
  CHECK(tenths(static_cast<int16_t>(0xFF5E)) == -101);
  CHECK(tenths(0) == 0);

  {  // Without the contact: a good AC with an ordinary compressor
    Bench b;
    b.hold(310, 2, 60);
    CHECK(!b.unit.running() && !b.unit.everRan());
    b.hold(310, 40, 1);  // one reading is not enough
    CHECK(!b.unit.running());
    b.hold(300, 110, 9);
    CHECK(b.unit.running());
    b.hold(280, 110, 50);
    CHECK(b.unit.runMinutes() >= 55 && b.unit.runMinutes() <= 60);
    for (int i = 0; i < 6; i++) {  // the compressor pauses and starts again: one run
      b.hold(275, 0, 10);
      CHECK(b.unit.running() && !b.unit.alarm());
      b.hold(272, 100, 10);
    }
    CHECK(b.unit.runMinutes() > 170);
    // Switched off in a warm room: the air at the outlet warms up slowly, which is no fault
    b.hold(280, 50, 30);
    b.hold(290, 20, 30);
    CHECK(b.unit.running() && !b.unit.alarm());
    const uint32_t lasted = b.unit.runMinutes();
    b.hold(290, 5, 30);
    CHECK(!b.unit.running() && !b.unit.alarm());
    CHECK(b.unit.runMinutes() - lasted <= 2);  // the wait at the end does not count
  }
  {  // Without the contact: too little gas, so it never gets going
    Bench b;
    b.hold(320, 50, 18);
    CHECK(b.unit.running() && !b.unit.alarm());
    b.hold(320, 50, 8);
    CHECK(b.unit.alarm());
    b.hold(320, 90, 2);  // repaired
    CHECK(!b.unit.alarm());
    // The same weak cooling near the set temperature is normal for an inverter AC
    Bench c;
    c.hold(255, 50, 120);
    CHECK(c.unit.running() && !c.unit.alarm());
  }
  {  // With the contact: a complete failure
    Bench b;
    b.closed = true;
    b.hold(310, 0, 5);
    CHECK(b.flap.fitted() && !b.unit.running());
    b.closed = false;
    b.hold(310, 0, 18);
    CHECK(b.unit.running() && !b.unit.alarm());
    b.hold(310, 0, 6);
    CHECK(b.unit.alarm() && b.unit.runMinutes() >= 23);
    b.closed = true;
    b.hold(310, 0, 5);
    CHECK(!b.unit.running() && !b.unit.alarm() && b.unit.everRan());
    // It cools well for an hour and then loses its cooling: told in the same run
    b.closed = false;
    b.hold(290, 100, 60);
    CHECK(!b.unit.alarm());
    b.hold(290, 30, 25);
    CHECK(b.unit.alarm());
    b.closed = true;
    b.hold(290, 30, 3);
    CHECK(!b.unit.running() && !b.unit.alarm());
    // Heating in winter: the air comes out warmer, and the room is cool
    b.closed = false;
    b.hold(200, -150, 120);
    CHECK(b.unit.running() && !b.unit.alarm());
  }
  {  // A swinging flap that comes near the magnet for a few seconds is still open
    Bench b;
    b.closed = true;
    b.hold(300, 0, 3);
    for (int i = 0; i < 10; i++) {
      b.closed = false;
      b.hold(300, 100, 1);
      b.closed = true;
      for (int s = 0; s < 6; s += 2) {
        b.flap.read(true, b.now);
        b.unit.flap(b.flap, b.now);
        b.now += 2000;
      }
      CHECK(b.unit.running());
    }
    CHECK(b.unit.runMinutes() >= 9);
  }
  {  // The contact is first seen closed after a run was guessed: that run ends
    Bench b;
    b.hold(300, 100, 30);
    CHECK(b.unit.running());
    b.closed = true;
    b.hold(300, 60, 3);
    CHECK(!b.unit.running() && b.unit.runMinutes() >= 28);
  }
  {  // A probe that breaks
    Probe p;
    p.missed(5 * kMinute);
    CHECK(!p.lost());
    p.missed(10 * kMinute);
    CHECK(p.lost());
    p.read(250, 11 * kMinute);
    CHECK(!p.lost() && p.good() && p.temperature() == 250);
    p.missed(13 * kMinute);
    CHECK(!p.lost() && !p.good());
    p.missed(22 * kMinute);
    CHECK(p.lost());
  }
  {  // The clock starting again after 49 days changes nothing
    Bench b(0u - 10 * kMinute);
    b.hold(320, 50, 30);
    CHECK(b.unit.alarm() && b.unit.runMinutes() >= 27 && b.unit.runMinutes() <= 30);
  }

  std::printf(failures ? "%d checks failed\n" : "AC logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
