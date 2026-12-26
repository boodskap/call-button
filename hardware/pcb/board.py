"""Call button board for its own case. x and y are the case's own (middle of the case = 0, 0)."""
from boardkit import Board, run
b = Board("call_button", "Call button board", version="0.2", date="2026-12-26",
          outline=[(-1.8, -18.6), (34.2, -18.6, 2.4), (34.2, 18.6, 2.4), (-1.8, 18.6)],
          holes=[(1.2, 15.6, 2.2), (1.2, -15.6, 2.2)],
          notes=["Pins as in call_button.ino: D0 switch to GND (pull-up inside the XIAO), D6 passive piezo buzzer, D7 green light."])
b.core(xiao=(22.3, 9.3), wio=(22.3, -9.3), rot=-90, d0="BUTTON", d6="BUZZER", d7="LIGHT")
b.battery(plug=(2.0, -8.6), fet=(17.4, -7.4), res=(17.4, -11.2))
b.radio_caps(c10u=(25.4, -7.4), c100n=(25.4, -11.2))
B = "Push switch, under the bridge"
b.wires("J2", 2, "SWITCH", {1: "BUTTON", 2: "GND"}, (0.4, 10.2), 0, None, B)
b.cap("C3", "100nF", {1: "BUTTON", 2: "GND"}, (9.0, 12.6), 90, block=B)
B = "Buzzer (passive piezo)"
b.wires("J3", 2, "BUZZER", {1: "BUZZER_OUT", 2: "GND"}, (0.4, 4.4), 0, None, B)
b.res("R2", "470", {1: "BUZZER", 2: "BUZZER_OUT"}, (9.0, 6.6), 90, block=B)
B = "Green light"
b.wires("J4", 2, "LIGHT", {1: "LIGHT_OUT", 2: "GND"}, (0.4, -1.4), 0, {1: "+", 2: "-"}, B)
b.res("R3", "470", {1: "LIGHT", 2: "LIGHT_OUT"}, (9.0, 0.6), 90, block=B)
run(b)
