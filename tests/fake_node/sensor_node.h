// Stands in for the shared sensor_node.h: its rounds and its waiting times, with a pretend receiver
// and a pretend LoRaWAN network in place of the radio.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);

#define LOG(...) do {} while (0)
enum Link : uint8_t { kHomeReceiver = 0, kLorawan = 1 };
struct FakeSettings { uint8_t link = kHomeReceiver; };
extern FakeSettings settings;
extern uint16_t failuresInARow, silentUplinks;
extern int32_t fakeBuzzer;
constexpr uint16_t LINK_CHECK_EVERY = 24;
inline int32_t setting(uint8_t code) {
  if (code == sensorlink::kBuzzer) return fakeBuzzer;
  for (const sensorlink::Item& i : PRODUCT_SETTINGS) if (i.code == code) return i.value;
  return 0;
}
inline void beginNode() { prepareSensor(); }
void runNode();
