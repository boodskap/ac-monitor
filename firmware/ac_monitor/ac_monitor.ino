// AC monitor: Seeed XIAO nRF52840 + Wio-SX1262 + two DS18B20 probes, one in the air that the air
// conditioner takes in and one in the air that it blows out, and an optional contact at its flap.
// Nothing connects to the AC's wiring. Sleeping, radio, LoRaWAN and settings are in sensor_node.h,
// which every sensor product shares.
#include <OneWire.h>

#include "ac_logic.h"
#include "sensor_node.h"

// Each probe has a pin of its own, with 4.7 k to 3V3, so that they cannot be mistaken for each other.
constexpr uint8_t PIN_AIR_IN = D0;
constexpr uint8_t PIN_AIR_OUT = D6;
constexpr uint8_t PIN_FLAP = D7;  // contact to GND: closed while the magnet is near, as when the AC is off

constexpr uint32_t CONVERSION_MS = 400;  // the DS18B20 needs 375 ms for steps of 0.125 °C

OneWire airIn(PIN_AIR_IN), airOut(PIN_AIR_OUT);
ac::Probe probeIn, probeOut;
ac::Flap flap;
ac::Unit unit;
bool converting = false;
uint32_t convertingSince = 0;
uint32_t sampledAt = 0;
bool sampledOnce = false;
bool batteryEmpty = false;

struct State {
  bool running, alarm, fault;
  bool operator!=(const State& o) const { return running != o.running || alarm != o.alarm || fault != o.fault; }
};
State measured = {}, told = {};  // what the report on its way says, and the last one that arrived

// ---------- Probes ----------

void startOne(OneWire& bus) {
  // 11 bits: write the scratchpad (two spare bytes and the resolution), and then measure
  if (!bus.reset()) return;
  bus.skip();
  bus.write(0x4E);
  bus.write(0);
  bus.write(0);
  bus.write(0x5F);
  bus.reset();
  bus.skip();
  bus.write(0x44);
}

void startConversion() {
  startOne(airIn);
  startOne(airOut);
  converting = true;
  convertingSince = millis();
}

// Returns false if the probe did not answer properly.
bool readProbe(OneWire& bus, int16_t& tenths) {
  uint8_t data[9];
  if (!bus.reset()) return false;
  bus.skip();
  bus.write(0xBE);
  for (uint8_t& b : data) b = bus.read();
  if (OneWire::crc8(data, 8) != data[8] || data[4] == 0) return false;
  const int16_t raw = static_cast<int16_t>(data[1] << 8 | data[0]);
  if (raw == 0x0550) return false;  // 85 °C: it lost power and has not measured
  tenths = ac::tenths(raw);
  return true;
}

void readInto(OneWire& bus, ac::Probe& probe, uint32_t now) {
  int16_t t;
  if (readProbe(bus, t)) probe.read(t, now);
  else probe.missed(now);
}

void collect() {
  converting = false;
  const uint32_t now = millis();
  readInto(airIn, probeIn, now);
  readInto(airOut, probeOut, now);
  if (probeIn.good() && probeOut.good()) {
    ac::Limits l;
    l.leastCooling = setting(sensorlink::kLeastCoolingC) * 10;
    l.high = setting(sensorlink::kHighC) * 10;
    l.delayMs = setting(sensorlink::kAlarmDelayMin) * ac::kMinute;
    unit.air(probeIn.temperature(), probeOut.temperature(), now, l);
  }
  sampledAt = now;
  sampledOnce = true;
}

// ---------- Flap ----------

void readFlap() {
  // The pull-up is on for a moment only: through a closed contact it would drain the battery.
  pinMode(PIN_FLAP, INPUT_PULLUP);
  delayMicroseconds(100);
  const bool closed = digitalRead(PIN_FLAP) == LOW;
  pinMode(PIN_FLAP, INPUT_PULLDOWN);  // no current either way, and never floating
  const uint32_t now = millis();
  flap.read(closed, now);
  unit.flap(flap, now);
}

State stateNow() { return {unit.running(), unit.alarm(), probeIn.lost() || probeOut.lost()}; }

// ---------- What sensor_node.h asks for ----------

void prepareSensor() {}

// Asked every two seconds while the sensor sleeps.
bool reportNow() {
  const uint32_t now = millis();
  if (converting) {
    if (now - convertingSince >= CONVERSION_MS) collect();
  } else if (!sampledOnce || now - sampledAt >= SAMPLE_EVERY_MS) {
    batteryEmpty = readBatteryMv() < BATTERY_STOP_MV;
    if (batteryEmpty) sampledAt = now;  // look again later
    else startConversion();
  }
  if (batteryEmpty) return false;
  readFlap();
  return stateNow() != told;
}

void measure(sensorlink::Report& report, float) {
  // Normally reportNow() has a recent reading. This is for the first round.
  if (converting || !sampledOnce || millis() - sampledAt > 2 * SAMPLE_EVERY_MS) {
    startConversion();
    delay(CONVERSION_MS);
    collect();
  }
  readFlap();

  measured = stateNow();
  // The receiver calls the second temperature temperature_2. So the air that comes out is left out
  // when the other probe is silent, or it would be taken for the room.
  if (probeIn.good()) {
    if (probeOut.good()) report.values.add(sensorlink::kCooling, probeIn.temperature() - probeOut.temperature());
    report.values.add(sensorlink::kTemperature, probeIn.temperature());
    if (probeOut.good()) report.values.add(sensorlink::kTemperature, probeOut.temperature());
  }
  report.values.add(sensorlink::kRunning, measured.running);
  if (unit.everRan()) report.values.add(sensorlink::kRunTime, unit.runMinutes());
  report.values.add(sensorlink::kAlarm, measured.alarm);
  report.values.add(sensorlink::kSensorFault, measured.fault);
}

void reported(bool delivered) {
  if (delivered) told = measured;
}

void setup() { beginNode(); }
void loop() { runNode(); }
