// Runs the sketch itself against a pretend receiver. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "call_button.ino"

#define CHECK(x) do { if (!(x)) { printf("Line %d: %s\n", __LINE__, #x); exit(1); } } while (0)

uint32_t fakeMs = 0;
bool fakeButtonDown = false, fakeLatch = false, fakeLight = false;
int fakeBeeps = 0;
uint16_t fakeLastHz = 0, failuresInARow = 0, silentUplinks = 0;
int32_t fakeBuzzer = 1;
FakePwm HwPWM2;
FakeSettings settings;

struct Edge { uint32_t at; bool down; };
static std::vector<Edge> edges;
static uint32_t lastLit = 0;  // when the light was last on
void delay(uint32_t ms) {
  for (; ms > 0; ms--) {
    fakeMs++;
    if (fakeLight) lastLit = fakeMs;
    while (!edges.empty() && edges.front().at <= fakeMs) {
      fakeButtonDown = edges.front().down;
      if (fakeButtonDown) fakeLatch = true;
      edges.erase(edges.begin());
    }
  }
}
static void press(uint32_t inMs, uint32_t length) {
  edges.push_back({fakeMs + inMs, true});
  edges.push_back({fakeMs + inMs + length, false});
}

struct Told { uint32_t at; int32_t called, count; };
static std::vector<Told> told;
static bool reachable = true;
static int rounds = 0;

// One round as in the real sensor_node.h: measure, send, tell the result, sleep.
void runNode() {
  rounds++;
  sensorlink::Report r;
  measure(r, 25);
  bool delivered;
  if (settings.link == kLorawan) {
    const bool asks = silentUplinks % LINK_CHECK_EVERY == 0;
    delay(3000);
    delivered = true;  // sent, which is all that LoRaWAN knows
    silentUplinks++;
    if (asks && reachable) silentUplinks = 1;
  } else {
    delay(reachable ? 400 : 8000);
    delivered = reachable;
  }
  if (reachable) told.push_back({fakeMs, r.values.get(sensorlink::kCalled, -1), r.values.get(sensorlink::kCount, -1)});
  failuresInARow = delivered ? 0 : failuresInARow + 1;
  reported(delivered);
  const uint32_t start = fakeMs, period = setting(sensorlink::kPeriodS) * 1000UL;
  while (fakeMs - start < period) {
    const uint32_t least = failuresInARow < 3 ? 5000 : failuresInARow < 10 ? 60000 : 600000;
    if (reportNow() && fakeMs - start >= least) return;
    delay(SLEEP_STEP_MS);
  }
}
// Goes on until the receiver was told exactly this, and returns when that was.
static uint32_t untilTold(int32_t called, int32_t count) {
  const size_t from = told.size();
  for (int i = 0; i < 200; i++) {
    loop();
    for (size_t k = from; k < told.size(); k++) if (told[k].called == called && told[k].count == count) return told[k].at;
  }
  printf("Never told %d, %d\n", called, count);
  exit(1);
}

int main() {
  setup();
  loop();
  CHECK(told.size() == 1 && told[0].called == 0 && told[0].count == 0 && fakeBeeps == 0);

  // A tap that is shorter than the time between two looks
  uint32_t pressedAt = fakeMs + 20000;
  press(20000, 60);
  const uint32_t first = untilTold(1, 1);
  CHECK(first - pressedAt < 1000);
  CHECK(fakeBeeps == 3 && fakeLastHz == 4000);  // one for the press, two for "received"
  CHECK(lastLit - first >= HEARD_LIGHT_MS && lastLit - first < HEARD_LIGHT_MS + 1000);
  // It ends after ten minutes, by itself.
  const uint32_t end = untilTold(0, 1);
  CHECK(end - first > 595000 && end - first < 605000 && !fakeLight && fakeBeeps == 3);

  // Holding it down for a minute is one call. Another press makes it known again, and lasts longer.
  press(10000, 60000);
  press(120000, 200);
  const uint32_t second = untilTold(1, 2), third = untilTold(1, 3);
  CHECK(third - second > 105000 && third - second < 115000);
  CHECK(untilTold(0, 3) - third > 595000);

  // Nobody hears it at first: a low tone once, flashes, and "received" when it gets through.
  reachable = false;
  press(10000, 200);
  fakeBeeps = 0;
  while (fakeBeeps < 2) loop();
  CHECK(fakeLastHz == 1500 && call.waiting());
  loop();
  CHECK(fakeBeeps == 2);  // the low tone comes only once
  reachable = true;
  untilTold(1, 4);
  CHECK(!call.waiting() && fakeLastHz == 4000);
  untilTold(0, 4);

  // Nobody hears it at all: it gives up, and the hourly report still brings the count.
  reachable = false;
  press(10000, 200);
  rounds = 0;
  const uint32_t start = fakeMs;
  while (fakeMs - start < 6 * 3600000UL) loop();
  CHECK(rounds < 25 && !fakeLight && !call.calling());
  // A new press is tried at once all the same.
  reachable = true;
  pressedAt = fakeMs + 20000;
  press(20000, 200);
  CHECK(untilTold(1, 6) - pressedAt < 1000);
  untilTold(0, 6);

  // Over LoRaWAN, "received" is only said when the network answered.
  settings.link = kLorawan;
  silentUplinks = 5;
  reachable = false;
  press(10000, 200);
  fakeBeeps = 0;
  while (fakeBeeps < 2) loop();
  CHECK(fakeLastHz == 1500 && call.waiting());
  reachable = true;
  while (call.waiting()) loop();
  CHECK(fakeLastHz == 4000);
  untilTold(0, 7);

  // Silent: only the light answers.
  fakeBuzzer = 0;
  fakeBeeps = 0;
  press(10000, 200);
  const uint32_t silent = untilTold(1, 8);
  CHECK(fakeBeeps == 0 && lastLit - silent >= HEARD_LIGHT_MS);
  puts("Sketch: all good");
}
