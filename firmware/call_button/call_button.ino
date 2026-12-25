// Call button: a press tells the home receiver or a LoRaWAN gateway that somebody is calling. The
// button beeps and lights up when it is pressed, and again when the call was received.
// For a Seeed XIAO nRF52840 with a Wio-SX1262 radio.
//
// "Received" means that the receiver or the network has the call. It does not mean that a person
// has seen it. This is a convenience and not an emergency device.
#include "sensor_node.h"

#include "call_logic.h"

constexpr uint8_t PIN_BUTTON = D0;  // the switch to GND, with 100 nF across it
constexpr uint8_t PIN_BUZZER = D6;  // 470 ohm and a passive piezo buzzer to GND
constexpr uint8_t PIN_LIGHT = D7;   // 470 ohm and a green LED to GND

PressFinder finder(ONE_PRESS_MS);
Call call;
uint32_t lightSince = 0, lightForMs = 0;
bool toldFailure = false;           // the "not received yet" tone was heard for this press
uint16_t silentBefore = 0;          // LoRaWAN: reports without a word from the network
bool askedNetwork = false;

void light(bool on) { digitalWrite(PIN_LIGHT, on ? HIGH : LOW); }

// The buzzer is loudest near 4000 Hz.
void beep(uint16_t hz, uint32_t ms) {
  if (!setting(sensorlink::kBuzzer)) return;
  const uint16_t top = 2000000UL / hz;
  HwPWM2.setClockDiv(PWM_PRESCALER_PRESCALER_DIV_8);  // 2 MHz
  HwPWM2.setMaxValue(top);
  HwPWM2.addPin(PIN_BUZZER);
  HwPWM2.begin();
  HwPWM2.writePin(PIN_BUZZER, top / 2, false);
  delay(ms);
  HwPWM2.stop();
  HwPWM2.removePin(PIN_BUZZER);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
}

// Whether the button was down at any time since the last call. The chip keeps this by itself, also
// while the radio is busy, and it costs no battery.
bool buttonLatched() {
  const uint32_t pin = g_ADigitalPinMap[PIN_BUTTON];
  const bool latched = nrf_gpio_pin_latch_get(pin);
  nrf_gpio_pin_latch_clear(pin);
  return latched;
}

void prepareSensor() {
  // Charge at 100 mA in place of 50, so that a 1000 mAh cell is full after a night on the charger.
  pinMode(PIN_CHARGING_CURRENT, OUTPUT);
  digitalWrite(PIN_CHARGING_CURRENT, LOW);
  pinMode(PIN_LIGHT, OUTPUT);
  light(false);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
  nrf_gpio_cfg_sense_input(g_ADigitalPinMap[PIN_BUTTON], NRF_GPIO_PIN_PULLUP, NRF_GPIO_PIN_SENSE_LOW);
  delay(5);  // until the capacitor is charged
  buttonLatched();
}

void lookAtButton() {
  const bool latched = buttonLatched();
  const bool down = digitalRead(PIN_BUTTON) == LOW;
  if (finder.look(latched, down, millis())) {
    call.press(millis());
    LOG("Call %lu\n", static_cast<unsigned long>(call.presses()));
    failuresInARow = 0;  // a new press is sent at once, however long the receiver was away
    toldFailure = false;
    light(true);
    beep(3000, 80);
  }
  call.tick(millis(), setting(sensorlink::kHoldMin) * 60000UL);
}

// On while the call was just received, short flashes while it is still trying, and else off.
void updateLight() {
  if (call.waiting()) {
    light(!toldFailure || millis() % 1000 < 100);
  } else {
    if (lightForMs && millis() - lightSince >= lightForMs) lightForMs = 0;
    light(lightForMs != 0);
  }
}

// sensor_node.h asks this every SLEEP_STEP_MS while the button sleeps.
bool reportNow() {
  lookAtButton();
  updateLight();
  // Once a call is over, telling so waits for the usual report if nobody has answered ten times.
  return call.due() && (call.calling() || failuresInARow < 10);
}

void measure(sensorlink::Report& report, float) {
  lookAtButton();
  call.sending();
  report.values.add(sensorlink::kCalled, call.calling());
  report.values.add(sensorlink::kCount, call.presses());
  // Over LoRaWAN a sent message says nothing about whether it arrived. So ask the network to answer
  // when it matters.
  askedNetwork = settings.link == kLorawan && call.due();
  if (askedNetwork) {
    silentBefore = silentUplinks;
    silentUplinks = LINK_CHECK_EVERY;
  }
}

void reported(bool delivered) {
  bool heard = delivered;
  if (askedNetwork) {
    heard = delivered && silentUplinks == 1;  // sensor_node.h sets it to 1 when the network answered
    if (!heard) silentUplinks = silentBefore + 1;
    askedNetwork = false;
  }
  if (call.sent(heard)) {
    LOG("Received\n");
    lightSince = millis();
    lightForMs = HEARD_LIGHT_MS;
    light(true);
    beep(3000, 120);
    beep(4000, 250);
  } else if (call.waiting() && !heard && !toldFailure) {
    LOG("Not received yet\n");
    toldFailure = true;
    beep(1500, 600);
  }
}

void setup() { beginNode(); }
void loop() { runNode(); }
