// Just enough of Arduino and the nRF52840 to run the sketch on a computer. Time passes only in delay().
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, D0 = 0, D6 = 6, D7 = 7, PIN_CHARGING_CURRENT = 22 };
enum { NRF_GPIO_PIN_PULLUP, NRF_GPIO_PIN_SENSE_LOW, PWM_PRESCALER_PRESCALER_DIV_8 };
extern uint32_t fakeMs;
extern bool fakeButtonDown, fakeLatch, fakeLight;
extern int fakeBeeps;
extern uint16_t fakeLastHz;
void delay(uint32_t ms);
inline uint32_t millis() { return fakeMs; }
inline void pinMode(uint8_t, uint8_t) {}
inline void digitalWrite(uint8_t pin, uint8_t level) { if (pin == D7) fakeLight = level; }
inline int digitalRead(uint8_t) { return fakeButtonDown ? LOW : HIGH; }

static const uint32_t g_ADigitalPinMap[] = {2};
inline void nrf_gpio_cfg_sense_input(uint32_t, int, int) {}
inline uint32_t nrf_gpio_pin_latch_get(uint32_t) { return fakeLatch; }
// As in the real chip, it stays set while the button is still down.
inline void nrf_gpio_pin_latch_clear(uint32_t) { fakeLatch = fakeButtonDown; }

struct FakePwm {
  uint16_t top = 0;
  void setClockDiv(int) {}
  void setMaxValue(uint16_t t) { top = t; }
  void addPin(uint8_t) {}
  void begin() {}
  void writePin(uint8_t, uint16_t, bool) { fakeBeeps++; fakeLastHz = 2000000UL / top; }
  void stop() {}
  void removePin(uint8_t) {}
};
extern FakePwm HwPWM2;
