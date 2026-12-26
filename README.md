# AC Monitor

A battery monitor for an air conditioner that you can print and build yourself. It compares the air going into the AC with the air coming out, and tells you when the cooling gets weak. That way you can call for service before the hottest week of the year.

Nothing connects to the AC's wiring. Two thin probes sit in the air stream, and the monitor sits on the wall beside the AC.

| The monitor and its two probe clips | Battery pack tipped out to charge |
|---|---|
| ![The monitor next to two probe clips](docs/images/closed.png) | ![The battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 84 × 75 × 24 mm. The probe cables are not drawn.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

## What it does

- **Warns about weak cooling.** A healthy split AC usually blows out air [more than 8 °C colder](https://www.lg.com/za/support/product-help/CT30004321-1433985001121) than it takes in. If yours stays below that for 20 minutes in a warm room, the receiver warns you.
- **Shows when the AC runs** and for how long, and the temperature of the room air.
- **Runs for a long time on one charge.** The battery pack snaps out and charges from any USB-C charger. [More below](#battery).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  I[Probe, air in] --> M[AC monitor]
  O[Probe, air out] --> M
  F[Flap contact, optional] --> M
  M -- LoRa --> R[Home receiver]
  M -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

### What a warning means

It means that something needs a look, and not what is wrong. Weak cooling can come from too little gas, a compressor that does not start, ice on the coil, or a dirty coil inside or outside. Clean the filters first, and then call a technician.

**A dirty filter alone may not show up.** Less air passes the coil, and at first that air can even come out colder. Keep cleaning the filters on time, whatever the monitor says.

### With and without the flap contact

The contact is a small magnetic switch at the flap that opens when the AC starts. It costs about ₹70 and is worth fitting:

| | With the contact | Without it |
|---|---|---|
| How it knows that the AC runs | The flap is open | The air comes out at least 3 °C colder |
| Weak cooling from the start | Warns | Warns |
| Cooling that fails during a run | Warns | Warns the next time the AC is switched on |
| No cooling at all | Warns | **Cannot tell it from an AC that is off** |
| "Running" ends | A minute after the flap closes | Up to 20 minutes after the air has warmed up |

## How it fits together

On the wall beside a split AC, with the lid and the front of the battery pack taken away:

![Cutaway: the open monitor on the wall beside a split AC, with one probe on top where air goes in, one in the outlet where cooled air comes out, and a magnetic contact at the flap](docs/images/cutaway.png)

Every part, taken apart:

![Exploded view: lid, battery pack shell, charger board, battery, pack cover, radio board, case, two probes and two probe clips](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified.

## Parts and cost

About **₹2,500** for one monitor, before delivery. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| 2 × DS18B20 steel probe, 1 m cable ([Robocraze](https://robocraze.com/products/ds18b20-waterproof-digital-thermometer-sensor-probe)). There is one with [3 m](https://robocraze.com/products/ds18b20-digital-temperature-sensor-probe-with-3m-waterproof-cable-7semi) for ₹305 | 128 |
| MC-38 wired contact, optional ([Robocraze](https://robocraze.com/products/mc-38-wired-magnetic-house-security-alarm-sensor-for-door-and-windows)) | 32 |
| Disc magnet 8 × 3 mm for the flap, optional ([Probots](https://probots.co.in/8mm-x-3mm-neodymium-round-magnet.html)) | 36 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| 2 resistors of 4.7 kΩ and one of 1 kΩ | 5 (est.) |
| M2.5 × 8 mm screws: 3 pan head for the pack, 4 countersunk for the lid | 30 (est.) |
| Wall screws with plugs, unless you use tape: two of 4 mm with a pan head, two of 3.5 mm countersunk | 20 (est.) |
| About 70 g of PETG or ASA filament | 80 (est.) |
| Wire, heat-shrink tube, mounting tape, cable ties 2.5 mm wide, epoxy | 170 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

These prices are for the hand-wired version. The [circuit board](#circuit-board), its parts and three M2 × 5 mm screws are extra, and we have no quote for them.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board and the battery cell before you print. Their sellers do not state every size. If yours differ, change `contact_l` and `contact_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one.

Use PETG or ASA with 4 walls and 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. PLA is not a good choice, because the charger gets warm and the latch bends often.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl` | 1 each |
| `pack_shell.stl`, `pack_cover.stl` | 1 each, and 1 more of each for a spare pack |
| `probe_clip.stl` | 2 |

[`ac_monitor_plate.3mf`](hardware/ac_monitor_plate.3mf) holds all the parts together, and [`ac_monitor.step`](hardware/ac_monitor.step) is for changing them in a CAD program.

## Wiring

This is the wiring by hand. The [circuit board](#circuit-board) below is the other way to build it.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Both probes, red | 3V3 |
| Both probes, black | GND |
| Air-in probe, yellow | D0, on the XIAO itself (see below) |
| Air-out probe, yellow | D6 |
| 4.7 kΩ resistors | One between D0 and 3V3, one between D6 and 3V3 |
| Flap contact, one wire | D7 through 1 kΩ |
| Flap contact, other wire | GND |

**Cut one pin before you join the two boards.** By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a small button from D0 to GND. The probe can work with the resistor, but pressing the button would cut off its reading.

1. Solder the battery lead to the BAT pads under the XIAO, because the radio board covers them later.
2. Cut the XIAO's D0 pin flush with its black strip, so that it can't enter the radio board. D0 is the first pin on the left with the XIAO's USB socket at the top.
3. Plug the boards together. With no battery, no USB and nothing else on D0, measure between D0 on the XIAO and 3V3. If the meter shows about 10 kΩ, the pin still touches the radio board.
4. Solder the air-in probe's yellow wire and its 4.7 kΩ resistor to D0 on the XIAO itself. Then do the rest of the wiring.

The radio board uses D1 to D5 and D8 to D10, so leave those free. The contact has to be closed while its magnet is near. Sellers call this type normally closed (NC) or normally open (NO), so check yours with a meter.

## Circuit board

The pictures of the board are [at the top of this page](#ac-monitor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it. The height of the radio board's sockets and the thickness of both radio boards are our estimates, so measure your kit first.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/ac_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

It carries the three resistors of the hand wiring, two capacitors for the radio, and a transistor (AO3401A) that is meant to protect the XIAO if the battery is connected the wrong way round. Pin D0 is not joined to the radio board there, so no pin has to be cut. No mains voltage goes on this board.

**To order it**, send [`ac_monitor_gerbers.zip`](hardware/pcb/fabrication/ac_monitor_gerbers.zip) to a board maker: 2 layers, 1.6 mm thick, lead-free finish. The [parts list](hardware/pcb/fabrication/ac_monitor_parts_list.csv) has no shop part numbers, because we could not check them. The [schematic](hardware/pcb/fabrication/ac_monitor_schematic.pdf), the [assembly drawing](hardware/pcb/fabrication/ac_monitor_assembly_drawing.pdf) and the KiCad 9 project are in [`hardware/pcb`](hardware/pcb).

| Plug | Type | What goes in |
|---|---|---|
| BATTERY | JST PH, 2 pins | The spring contacts in the case. Mind + and − |
| AIR IN | JST XH, 3 pins | Probe for the air going in: red to 3V, yellow to D, black to G |
| AIR OUT | JST XH, 3 pins | Probe for the air coming out, wired the same way |
| FLAP | JST XH, 2 pins | Flap contact, either way round. Optional |

The two probes have the same plug, so mark the air-out cable and its plug with tape.

1. Solder the small parts, or have the board maker do it. Then solder the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through the two inner holes, + to + and − to −. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them to 2 mm or less.
3. Solder two rows of 7 pins for the radio board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Before the battery comes near: check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB first, without the battery, and [load the program](#loading-the-firmware). Do this before the board goes into the case, because the USB socket then faces the wall of the case.
6. Lead the cables through the case's holes, tie them, and only then fit their plugs.
7. If you mount the case with screws, put all four into the wall now: the board covers two of them. Then fasten the board on its three posts with M2 × 5 mm screws. **Longer ones can come through the floor.**
8. Finish all soldering before the battery cell goes into the pack. Check the polarity at the BATTERY plug with a meter, and plug it in without USB.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **OneWire 2.3.8**. OneWire prints a "fallback mode" warning for this board, which is expected.
3. Open `firmware/ac_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

One green blink means that the radio works, and five red ones that it does not.

## Putting it together

First load the firmware and try everything on the table. Keep the flap contact's magnet away from it, and hold the air-out probe in cold water: within five minutes the receiver should show the AC as running. Take it out again before you go on.

![Inside of the case: radio on the right, cable holes in the far wall](docs/images/inside.png)

1. Mark the cable of the air-out probe with tape at both ends.
2. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
3. Bring the cables in through the three holes. Put a cable tie round each one just inside the wall, so that it cannot be pulled out.
4. Solder everything as in the wiring diagram, with the XIAO's D0 pin [cut and checked](#wiring), insulate every joint, and stick in the radio, or fit the [circuit board](#circuit-board) instead. If you mount the case with screws, put the two at the ends of this bay into the wall first. Keep the antenna flat along a side wall. Screw on the lid.
5. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
6. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover.
7. Press each probe into its clip. Lead a cable tie through the window below the probe and over it, and pull it tight.
8. Put the pack's two tabs into the slots, and press the other end down until it clicks.

## Fitting it to the AC

![Where the probes, the contact and the monitor go on a split AC](docs/images/where_it_goes.png)

> [!WARNING]
> - Switch the AC off at its mains switch, and wait until the fan stands still. A remote control does not cut the power.
> - Never open a cover that is held by screws. There is mains voltage behind it.
> - Stand on a steady ladder, with somebody holding it.
> - Find out where cables and pipes run before you drill into the wall. Strong mounting tape needs no drilling.

1. **Air in.** Tie the clip to the bars of the intake grille, on top of a split AC. Leave the front panel free to open, so that the filters can still be cleaned.
2. **Air out.** Tape the marked clip to a clean, dry face near the end of the outlet, with the probe lying along the flap. It has to be in the cold air and well in front of the fan. Nothing may reach the fan, even if the tape comes off: pull gently at the clip, and tie its cable to something outside the outlet as well.
3. **Flap contact.** Tape its wired half to the body and the small magnet to the flap, so that they are close when the flap is shut. Check with a meter that the contact closes there and opens as the flap opens. The contact's own magnet is heavy for the flap's little motor. If the cable is short, lengthen it.
4. **The monitor.** Hold it with strong tape over its whole back, or with **all four** wall screws: two behind the battery pack and two at the ends of the electronics bay. With only the two behind the pack, a pull at the lid can crack the floor in our simulation. Mount it on the wall beside the AC, never below it, where water may drip. Turn it so that the letters on the lid read upright. The cables then leave downward: let them hang in a loop, so that water drips off instead of running into the case.
5. Move the flap by hand through its whole way. Nothing may touch. Then switch the AC on and listen for rubbing.

On a window AC, the intake and the outlet are side by side in the front. Tie or tape both clips to the grille there. It has no flap that closes, so leave out the contact.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The monitor has its own card there.
2. Leave the AC off for five minutes, so that the monitor sees the flap closed once.
3. Run the AC in cooling mode for half an hour, at a low temperature setting, and note `cooling_c`. That is what your AC does when it is healthy. If it is well above or below 8, set `least_cooling_c` about 3 °C lower than your number.

It reports every half hour, and at once when the AC starts or stops, or a warning starts or ends:

| Name | Meaning |
|---|---|
| `cooling_c` | how much colder the air comes out |
| `temperature_c` | the air going in, which is about the room's |
| `temperature_2_c` | the air coming out |
| `running` | whether the AC runs |
| `run_time_min` | how long this run has lasted, or the last one did |
| `alarm` | the AC runs but does not cool well |
| `sensor_fault` | a probe has not answered for 10 minutes |

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 1800 | Time between reports |
| `least_cooling_c` | 8 | Weak cooling is less than this |
| `high_c` | 27 | It only warns while the air going in is warmer than this. Set it at least 1 °C above the temperature that you choose on the AC |
| `alarm_delay_min` | 20 | How long the cooling has to be weak before it warns |

`high_c` is there because every AC cools less once the room is cool enough: an inverter AC slows down, and an ordinary one switches its compressor off for a while.

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the monitor again.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"least_cooling_c": 7}`. `{"link": "receiver"}` goes back to the home receiver.

## Battery

**Expected life: a little over a year on one charge.** This is a calculation and not a measurement. It takes about 3 mAh a day, half of it the cell's own loss, from about 1500 usable mAh, with a measurement every 2 minutes and a report every half hour. A weak radio link shortens it, and so does an AC that is switched on and off many times a day.

There is no solar panel, because rooms are too dark for one. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. The cables and probes stay where they are.
2. Plug a standard USB-C cable and charger into the pack. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

The monitor does not watch anything while the pack is out. A second pack avoids that gap. The receiver says when the battery is low. It cannot show that the pack is charging: the light on the charger board does that.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## Limits and cautions

- **Fan mode looks like a fault.** With the flap contact fitted, an AC that only blows air in a warm room brings a warning after 20 minutes.
- **It is about cooling.** Heating in winter shows as a negative `cooling_c` and is not judged.
- **The place of the air-out probe matters.** At the edge of the air stream it reads too warm. Try another spot if the cooling looks too small from the start.
- **Accuracy.** The DS18B20's maker states ±0.5 °C from −10 to 85 °C, so the difference can be 1 °C off. Many probes sold cheaply hold copies of the chip. Compare both in one glass of water.
- **Small magnets are dangerous if swallowed.** Keep the disc magnet away from children, and check now and then that it still holds.
- **Warranty.** Ask the AC's maker if you are unsure whether tape or clips on the unit matter.
- **Battery.** Do not use a swollen, dented or unprotected cell, and keep the case dry.
- **Privacy.** The readings tell when somebody is at home. Reports to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the AC monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 230 x 220 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This repository is meant as a starting point for a company that wants to develop it further.

**Untested so far:** the circuit board, the printed fits and the latch, the radio range beside a steel-backed AC, the real battery life, the limit of 8 °C and the 20 minutes on real ACs, how long the tape holds in cold, damp air, and whether the small magnet closes the contact on different flaps.

**What to improve**

- Record several makes of AC, inverter and ordinary, healthy and faulty, through a hot season, and set the limits from that.
- Add humidity sensors. Part of the cooling goes into drying the air, so temperature alone understates it on humid days.
- Learn what is normal for each AC, and report a slow decline over weeks.
- Replace the taped clips with moulded ones for common grilles, and the flap contact with a sensor inside the outlet clip that feels the air move.
- One circuit board with its own certified radio module, in place of the carrier board and the two bought ones, a charger that watches the cell's temperature, and a moulded case of flame-retardant plastic.
- A secret key for each unit, set at the factory, encrypted reports and signed updates.

**Standards and approvals to look at**

| Subject | Where to start |
|---|---|
| Radio | India: equipment type approval from WPC. Europe: Radio Equipment Directive with EN 300 220. United States: FCC Part 15, on another frequency band |
| Battery | IS 16046 or IEC 62133-2, BIS registration in India, UN 38.3 for transport |
| Electrical safety and fire | IEC 62368-1, and UL 94 for the plastic |
| Interference | EN 301 489 for radio equipment |
| Materials and waste | RoHS, and India's e-waste and battery waste rules |

This list is a start and not legal advice. A test laboratory can say what applies to your version and country.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/ac_monitor`](firmware/ac_monitor) | The program. `ac_monitor.ino` and `ac_logic.h` are about air conditioners. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model and its pictures in `source`. The circuit board is in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib) and [OneWire](https://github.com/PaulStoffregen/OneWire), which have MIT-style licenses too.
