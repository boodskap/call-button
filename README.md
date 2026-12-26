# Call Button

A large button for a bedside, a sickroom or a workshop. One press tells the rest of the house that somebody is calling. It has its own battery, and you can print and build it yourself.

| In its cradle | Lifted out to charge |
|---|---|
| ![The call button in its cradle, with a large orange button and a small green light](docs/images/call_button.png) | ![The call button lifted out of its cradle](docs/images/lift_out.png) |

The case is 73 × 42 × 32 mm, or 100 × 47 mm on the table with its cradle.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!CAUTION]
> **This is a convenience, not an emergency or medical device.** A radio message can be lost, the battery can run out, and nobody may be looking. Never make it the only way for somebody to get help. Keep a telephone or a certified alarm within reach.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Easy to press.** The button is 30 mm across and is meant to work wherever on it you press. A short tap is enough. Holding it down does no harm, and shaking presses within a second count as one.
- **Answers every press.** It beeps and lights up at once. When the receiver has the call, it plays two rising tones and the light stays on for four seconds.
- **Says when it did not work.** A low tone and a flashing light mean that nobody has received the call yet. It keeps trying.
- **Ends by itself.** A call stays up for ten minutes after the last press, or as long as you choose.
- **Runs for most of a year on a charge.** That is [worked out, not measured](#battery-life). It charges with any USB-C cable and charger.
- **Home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the calls on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  A[Call button] -- LoRa --> R[Home receiver]
  A -- LoRaWAN --> G[Gateway and network server]
  R --> D[“Someone is calling” on the display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

> [!NOTE]
> The two rising tones mean that the receiver or the network has the call. They do not mean that a person has seen it. The receiver shows calls but makes no sound, so set up an alert in Boodskap, or put the receiver where somebody looks.

## How it fits together

![Cutaway of the call button on a bedside table](docs/images/cutaway.png)

![Exploded view of the call button with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model, with the [circuit board](#circuit-board) in it. You can also [wire it by hand](#wiring): the case takes both. Small details on the bought boards are simplified.

## Parts and cost

One button costs about **₹1,930** in parts, plus about ₹180 for the case and assembly materials, before delivery. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors. Prices were seen in December 2026, and those marked "est." are estimates.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **1,930** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| LiPo cell 103035, 3.7 V 1000 mAh, with protection board | 1 | 250 (est.) |
| Passive piezo buzzer TDK PS1240, 12.2 mm ([DigiKey India](https://www.digikey.in/en/products/detail/tdk-corporation/PS1240P02BT/935930)) | 1 | 53 |
| Push switch 12 × 12 × 7.3 mm with a square stem ([Electronic Spices](https://electronicspices.com/product/12x12x7-3mm-tactile-push-button-switch-with-red-round-cap-5pcs-each), pack of 5). Leave off the small caps that come with it | 1 | 49 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Green LED, 3 mm ([Robocraze](https://robocraze.com/products/3mm-green-led-pack-of-10), pack of 10) | 1 | 13 |
| Resistors 470 Ω (2), capacitor 100 nF ceramic | 1 set | 10 (est.) |
| **Case and assembly** | | **180 (est.)** |
| PETG filament, about 41 g | | 55 |
| M2.5 × 8 mm pan head screws (8) | | 25 |
| Foam tape, thin wire, heat-shrink, glue | | 100 |

No Indian shop with this exact cell in stock is confirmed yet. Any protected 3.7 V LiPo cell up to 35 × 30 × 10 mm fits. The common 503035 (500 mAh) works too, for roughly half the time.

With the [circuit board](#circuit-board), its small parts replace the resistors, the capacitor and the JST plug above, and two M2 × 5 mm screws hold it. The table does not count the board itself. Its price depends on the maker and on how many you order.

You also need a soldering iron, a meter, a USB-C cable and a USB charger.

## Printing

> [!TIP]
> Measure the switch before you print. If its stem is not 3.8 mm square, change `stem` in [`cap.part.txt`](hardware/source/cap.part.txt), or file the hole.

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and none needs supports. [`call_button_plate.3mf`](hardware/call_button_plate.3mf) holds all of them together. [The STEP file](hardware/call_button.step) and [the source of the 3D model](hardware/source) are there for changes.

| File | What it is |
|---|---|
| `tub.stl` | The case, with posts for the circuit board |
| `lid.stl` | The lid, with the hole for the button, four posts and the seat for the buzzer below |
| `cap.stl` | The large button |
| `bridge.stl` | Holds the switch under the button |
| `cradle.stl` | Stays on the table or the wall |

Print one of each in PETG, with a 0.4 mm nozzle, 0.2 mm layers and 4 walls. The bridge should be solid (100% infill), and the button looks better with 0.16 mm layers. Another color for the button makes it easier to find.

> [!WARNING]
> The case and the lid changed on 25 December 2026, to make room for the circuit board: the case is 2 mm taller, and the buzzer sits in the lid. Do not mix them with older prints of each other.

## Wiring

This is the way to build it without the circuit board.

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| D0 | One leg of the switch |
| GND | The other leg of the switch |
| D0 | GND, through the 100 nF capacitor |
| D6 | One leg of the buzzer, through 470 Ω. Its other leg goes to GND |
| D7 | Long leg of the LED, through 470 Ω. Its short leg goes to GND |

The switch has four legs, joined in pairs. Use two that connect only while it is pressed.

The radio uses D1 to D5 and D8 to D10, so leave those free.

Do these steps in this order, before you wire anything else:

1. Solder the battery lead to the BAT pads. They are under the XIAO, and the radio board covers them later.
2. **Cut the XIAO's D0 pin** flush with its black strip, so that it cannot enter the radio board. D0 is the first pin on the left with the USB socket at the top. If the strip is not soldered yet, pull that one pin out of it instead.
3. Join the two boards.
4. Check D0 with a meter, with no battery and no USB. There must not be about 10 kΩ between D0 and 3V3. If there is, the pin still touches the radio board.
5. Solder the wire for the switch and the capacitor to D0 on the XIAO itself.

The cut is there because the radio board has its own small button on D0, and a 10 kΩ resistor from D0 to 3V3. Without the cut, that button would also send calls, and a call button that is held down or stuck would use about 8 mAh a day more. This comes from Seeed's board files and has not been measured. The firmware turns on the XIAO's own pull-up for D0, also in sleep, so no resistor is needed.

## Circuit board

The pictures of the board are [at the top of this page](#call-button).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The switch, the buzzer and the light stay in the lid, each on two wires.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/call_button_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit. Order version 0.2 or later: version 0.1 had almost no room at two corners of the case.

| In [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| `call_button.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Changing it in KiCad 9 |
| [`fabrication/call_button_gerbers.zip`](hardware/pcb/fabrication/call_button_gerbers.zip) | The board maker |
| [`call_button_parts_list.csv`](hardware/pcb/fabrication/call_button_parts_list.csv), [`call_button_placement.csv`](hardware/pcb/fabrication/call_button_placement.csv) | Having the small parts fitted. Shop part numbers are left empty: whoever orders chooses and checks them |
| [`call_button_schematic.pdf`](hardware/pcb/fabrication/call_button_schematic.pdf), [`call_button_assembly_drawing.pdf`](hardware/pcb/fabrication/call_button_assembly_drawing.pdf) | Building and reviewing |
| `call_button.step` | The board in 3D |

**To order it:** 36 × 37.2 mm, 2 layers, 1.6 mm thick, lead-free finish. Measure a radio kit first. The height of the LoRa board's sockets (8.5 mm) is assumed, and there is about 0.7 mm of air between that board's pins and the buzzer above.

| On the board | What goes there |
|---|---|
| BATTERY | The cell, on a JST **PH** plug (2.0 mm). Plus and minus are marked |
| SWITCH | Two wires from the switch, either way round |
| BUZZER | Two wires from the buzzer, either way round |
| LIGHT | The LED: + to its long leg, − to its short leg |

**What is different from the hand wiring**

- D0 is not joined to the LoRa board here, so **do not cut the XIAO's pin**. Never plug the LoRa board onto the XIAO itself when you use this board.
- A transistor (Q1) keeps a reversed battery away from the XIAO. Check the polarity with a meter all the same.

**Build it in this order**

1. Solder the small parts, or have the board maker do it. The ones under the radio boards can't be reached later. Then solder the battery socket.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on, with the two wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the wires, and cut them to 2 mm or less.
3. Solder two 1 × 7 pin rows for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Solder the six wires for the switch, the buzzer and the light, about 8 cm long. All soldering is done before the battery goes into the case.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Give it power from USB only, and load the program. Then unplug USB, check the battery's polarity with a meter, and plug the battery in.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/call_button`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your button. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

## Putting it together

Test everything on the table first: press the switch, and listen for the beep and then the two rising tones.

![The lid raised above the case, with the battery on the left and the circuit board on the right](docs/images/inside.png)

1. Bend the switch's legs out sideways and solder a wire to each of the two you use. Bring the wires down through the bridge's slots and insulate them. Nothing sharp may point down at the battery.
2. Lay the lid upside down. Put the button into its hole from below, so that its rim stays inside.
3. Set the switch on the bridge, between the two small ribs, with its stem in the button's square hole. Screw the bridge to the four posts. The button should click wherever you press it, and come back up.
4. Push the LED into its hole from below and fix it with a drop of glue. Bend its legs flat and insulate them.
5. Glue the buzzer into its round seat below the lid with a ring of silicone or glue at its edge, its opening on the sound hole. Bend its legs flat and insulate them.
6. Fit the electronics, USB-C socket in the opening:
   - **Circuit board:** hold its battery side up a little, push the other edge under the two small hooks at the end wall, and lower it onto its posts. Fix it with two M2 × 5 mm screws. Longer ones can come through the floor.
   - **Wired by hand:** stick the radio stack to the floor with foam tape, behind the two hooks, on the side of the USB opening.

   Try a cable now.
7. Stick the battery flat on the floor at the other end with foam tape, its 35 mm side across the case and its wires at the side. The low fence keeps it off the board. Never press, bend or pierce it.
8. Stick the antenna flat on the long front wall, above the level of the battery and clear of the bridge.
9. Plug in the battery and close the lid with the four side screws. Check that no wire is caught between the bridge and the battery.

![Cut through the middle, from the button down to the battery](docs/images/section.png)

The button rests on the switch and is held in by its rim. Pressed at one side, it tips on the other side of the rim and still works the switch. About 4 mm of air stays between the bridge's screws and the battery, so that the cell has room to swell a little with age.

## Using it

1. Fix the cradle with double-sided tape or two screws, on a table or a wall. It has to be within easy reach, also lying down.
2. Press the case in until both sides click.
3. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The button has its own card there. Give it a name that says where it is, such as "Grandmother's room".
4. **Try it from that place,** with the doors shut, and with the person who will use it. Repeat this now and then.

| You hear and see | It means |
|---|---|
| A short beep, light on | The press was noticed |
| Two rising tones, light on for 4 seconds | The receiver has the call |
| One long low tone, flashing light | Nobody has received it yet. It keeps trying |
| Nothing at all | The battery is empty or something is broken |

The beep and the two tones come within about a second if the radio reaches well, and the low tone after about ten seconds. A press within a few seconds of the last one is beeped at once, but sent a little later.

A call cannot be taken back at the button. That is on purpose, so that nobody cancels their own call by holding it down. A new press during a call sends it again and starts the ten minutes anew. The receiver already shows "Someone is calling" then, so only `count` goes up.

**To charge it,** plug a USB-C cable into its side, or lift it out of the cradle and take it to a charger. A full charge takes a night. It goes on working while it charges.

### What it reports

It reports each press at once, and otherwise every hour to show that it still works. The receiver marks it when nothing has come for about three hours.

| Name | Meaning |
|---|---|
| `called` | Whether somebody is calling. The receiver warns when this says yes |
| `count` | How many times it was pressed since it was switched on |
| `battery_mv`, `battery_low` | Its battery |

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 3600 | Seconds between the reports that say "still here". Calls do not wait for them |
| `hold_min` | 10 | Minutes that a call stays up after the last press |
| `buzzer` | 1 | 0 for silent. The light still answers |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect it, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. While the Serial Monitor is open, the button does not work. Closing it starts the button again. A setting sent by radio arrives with the next report.

## Battery life

Expect to charge it about **every eight months to a year**. This is an estimate for a new 1000 mAh cell at the home receiver, with ten calls a day. It has not been measured.

| Per day | About mAh |
|---|---|
| Sleeping, and looking at the button ten times a second (if the boards draw more than expected) | 1.0 (2.0) |
| 24 reports | 0.2 |
| Ten calls, with sound and light | 0.2 |
| The cell's own loss, taken as 3% a month, and its protection board | 1.1 |
| **Together** | **2.5 (3.5)** |

This counts 85% of the cell's capacity. The receiver warns when the battery is low. **Charge it then:** the button itself does not show it. A receiver that is switched off, and LoRaWAN over a long distance, use more.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. Make the network server or Boodskap alert you when `called` is true.
4. To change a setting, send a downlink on port 1, such as `{"hold_min": 5}`. `{"link": "receiver"}` goes back to the home receiver.

With each call the button asks the network for an answer, and plays the two rising tones only when one comes. It keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. Calls may pass it: up to six at a time, at least a minute apart, and then one an hour. **So a home receiver suits a button that is pressed often better.** If the button has lost its connection to the network, it tries to get back only every ten minutes.

## Limits and cautions

- **Not for emergencies.** See the top of this page. That goes for falls, illness, and anyone who cannot be left alone.
- **No answer back.** The button cannot tell whether a person has seen the call.
- **If nobody receives it,** it tries again after a few seconds, then every minute, and after ten tries every ten minutes until the call ends. After that, only `count` tells of it.
- **Dry places only.** The USB opening and the gap around the button let water in. It is not for a bathroom or for wet hands.
- **Small children.** The button cap, the screws and the battery inside are not for small children. Keep the screws tight.
- **Range and metal.** Walls, metal beds and metal cabinets weaken the radio. Try the place before you fix the cradle.
- **Loudness** has not been measured. The buzzer is small and sits in a closed case, so it is meant for the person beside it.
- **Battery.** Do not use a swollen, dented or unprotected cell. Charge where you can see it, at room temperature, and not under a pillow or blanket.
- **Privacy.** Calls say when somebody needs help. To the home receiver they are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the call button and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 175 x 150 x 85 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print and its snap fit, the feel and force of the button and how it works when pressed at its edge, the wiring, the circuit board, the radio range, the loudness, the battery life, and years of use.

**What to improve**

- Try it with the people it is for: weak or shaking hands, poor sight, poor hearing.
- An answer from a person: a key on the receiver that says "I am coming" and lights the button up.
- A sign of low battery on the button itself.
- One board with its own certified radio module, switch, light and charger, in place of the bought radio boards. A battery with a temperature sensor, and a measured sleep current. Waking on the press, in place of looking ten times a second, saves some more.
- A sealed case that can be wiped clean, with a soft button molded in, and a version on a cord or a wristband.
- A different key in each unit, set at the factory, encryption on the home link, and software updates by radio or Bluetooth.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |
| Selling it as an alarm for people who need help | A different class of product: EN 50134 for social alarm systems, and possibly medical device rules. This design does not claim to meet them |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/call_button`](firmware/call_button) | The program. `call_button.ino` and `call_logic.h` are about the button. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model, and the [circuit board](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too. The 3D shapes of the standard parts in `hardware/pcb/call_button.step` come from KiCad's library (CC BY-SA 4.0, with an exception for designs that use them).
