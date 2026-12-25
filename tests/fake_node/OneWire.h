// A one-wire bus with one pretend DS18B20 on it.
#pragma once
#include "Arduino.h"

struct FakeProbe {
  bool there = true;
  bool damaged = false;  // answers with a wrong checksum
  int16_t raw = 0;       // sixteenths of a degree
};
extern FakeProbe fakeProbes[8];  // by pin number

class OneWire {
 public:
  explicit OneWire(uint8_t pin) : probe_(fakeProbes[pin]) {}
  bool reset() { at_ = 0; return probe_.there; }
  void skip() {}
  void write(uint8_t) {}
  uint8_t read() {
    const uint16_t raw = static_cast<uint16_t>(probe_.raw);
    uint8_t d[9] = {uint8_t(raw & 0xFF), uint8_t(raw >> 8), 0, 0, 0x5F, 0xFF, 0, 0x10, 0};
    d[8] = crc8(d, 8) ^ (probe_.damaged ? 1 : 0);
    return d[at_++];
  }
  static uint8_t crc8(const uint8_t* data, uint8_t length) {
    uint8_t crc = 0;
    while (length--) {
      crc ^= *data++;
      for (int i = 0; i < 8; i++) crc = crc & 1 ? (crc >> 1) ^ 0x8C : crc >> 1;
    }
    return crc;
  }

 private:
  FakeProbe& probe_;
  int at_ = 0;
};
