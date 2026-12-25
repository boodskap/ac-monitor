// Runs the sketch itself against pretend probes and a pretend flap. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "Arduino.h"
#include "OneWire.h"
uint32_t fakeMs = 0;
bool fakeFlapClosed = false;
uint16_t fakeBatteryMv = 4000;
FakeProbe fakeProbes[8];

#include "ac_monitor.ino"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static void set(float in, float out) {
  fakeProbes[D0].raw = static_cast<int16_t>(in * 16);
  fakeProbes[D6].raw = static_cast<int16_t>(out * 16);
}
static int early = 0;
static bool receiverThere = true;
static sensorlink::Report round() {
  sensorlink::Report r;
  measure(r, 25);
  reported(receiverThere);
  return r;
}
// Sleeps as sensor_node.h does. The report of an early wake is sent at once.
static void sleepMinutes(uint32_t minutes) {
  const uint32_t start = millis();
  while (millis() - start < minutes * 60000) {
    if (reportNow()) {
      early++;
      round();
    }
    delay(2000);
  }
}

int main() {
  set(31, 30.5f);
  fakeFlapClosed = true;
  setup();
  sensorlink::Report r = round();
  // Cooling first, then the room, then the air that comes out
  CHECK(r.values.count == 6);
  CHECK(r.values.list[0].code == sensorlink::kCooling && r.values.list[0].value == 5);
  CHECK(r.values.list[1].code == sensorlink::kTemperature && r.values.list[1].value == 310);
  CHECK(r.values.list[2].code == sensorlink::kTemperature && r.values.list[2].value == 305);
  CHECK(r.values.get(sensorlink::kRunning, 9) == 0 && r.values.get(sensorlink::kAlarm, 9) == 0);
  sleepMinutes(60);
  CHECK(early == 0);

  // The AC is switched on: told at once, and again when it is switched off
  fakeFlapClosed = false;
  set(29, 18);
  sleepMinutes(40);
  CHECK(early == 1);
  r = round();
  CHECK(r.values.get(sensorlink::kRunning, 0) == 1 && r.values.get(sensorlink::kCooling, 0) == 110);
  CHECK(r.values.get(sensorlink::kRunTime, 0) == 40);
  // Its cooling fails
  set(30, 28);
  sleepMinutes(25);
  CHECK(early == 2 && round().values.get(sensorlink::kAlarm, 0) == 1);
  fakeFlapClosed = true;
  sleepMinutes(5);
  CHECK(early == 3);
  r = round();
  CHECK(r.values.get(sensorlink::kRunning, 9) == 0 && r.values.get(sensorlink::kAlarm, 9) == 0);
  CHECK(r.values.get(sensorlink::kRunTime, 0) == 66);

  // The probe in the outlet stops answering: a fault, and no cooling is made up
  fakeProbes[D6].damaged = true;
  sleepMinutes(15);
  r = round();
  CHECK(r.values.get(sensorlink::kSensorFault, 0) == 1 && !r.values.find(sensorlink::kCooling));
  CHECK(r.values.get(sensorlink::kTemperature, 0) == 300 && early == 4);
  // The other one does: the outlet must not be shown as the room
  fakeProbes[D6].damaged = false;
  fakeProbes[D0].there = false;
  sleepMinutes(15);
  r = round();
  CHECK(!r.values.find(sensorlink::kTemperature) && r.values.get(sensorlink::kSensorFault, 0) == 1);
  fakeProbes[D0].there = true;
  sleepMinutes(5);
  CHECK(round().values.get(sensorlink::kSensorFault, 9) == 0);

  // An empty battery is left alone
  fakeBatteryMv = 3200;
  sleepMinutes(3);
  early = 0;
  fakeFlapClosed = false;
  sleepMinutes(60);
  CHECK(early == 0);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
