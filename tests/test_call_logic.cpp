#include "../firmware/call_button/call_logic.h"

#include <cstdio>
#include <cstdlib>
#include <initializer_list>

#define CHECK(x) do { if (!(x)) { printf("Line %d: %s\n", __LINE__, #x); exit(1); } } while (0)

int main() {
  for (uint32_t t0 : {0u, 5000000u, 0xFFFFF000u}) {  // the last one: the clock starts over
    PressFinder f(1000);
    CHECK(!f.look(false, false, t0));
    CHECK(f.look(true, false, t0 + 100));       // came and went between two looks
    CHECK(!f.look(true, false, t0 + 400));      // a hand that shakes
    CHECK(!f.look(false, false, t0 + 1200));
    CHECK(f.look(true, true, t0 + 1300));       // held down for long: one press
    for (uint32_t t = 1400; t < 30000; t += 100) CHECK(!f.look(true, true, t0 + t));
    CHECK(!f.look(true, false, t0 + 30000));    // let go
    CHECK(!f.look(false, false, t0 + 30100));
    CHECK(f.look(true, true, t0 + 30200));

    const uint32_t hold = 600000;
    Call c;
    CHECK(!c.due() && !c.calling() && !c.waiting());
    c.press(t0);
    CHECK(c.due() && c.calling() && c.waiting());
    c.sending();
    CHECK(!c.sent(false) && c.due() && c.waiting());
    c.sending();
    CHECK(c.sent(true) && !c.due() && !c.waiting() && c.calling());
    c.sending();
    CHECK(!c.sent(true));                       // a later report is no news to the caller
    c.press(t0 + 300000);                       // calls again: told again, and for longer
    CHECK(c.due() && c.presses() == 2);
    c.sending();
    c.press(t0 + 301000);                       // once more while that is being sent
    CHECK(!c.sent(true) && c.due() && c.waiting());
    c.sending();
    CHECK(c.sent(true));
    c.tick(t0 + 900999, hold);
    CHECK(c.calling() && !c.due());
    c.tick(t0 + 901000, hold);
    CHECK(!c.calling() && c.due());
    c.sending();
    CHECK(!c.sent(true) && !c.due());

    c.press(t0 + 2000000);                      // nobody hears it until it is over
    c.sending();
    c.sent(false);
    c.tick(t0 + 2600000, hold);
    CHECK(!c.calling() && !c.waiting() && c.due() && c.presses() == 4);  // the count still tells
  }
  puts("Call logic: all good");
}
