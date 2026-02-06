# Injector Pulser — Project Context (for GitHub / other computer)

## What this is
TBI (Throttle Body Injection) injector pulser for ultrasonic cleaning. Arduino pulses one or two GM TBI injectors at adjustable pulse width and cycle period. Used with 12V supply and N-channel MOSFETs (or relays); optional potentiometers for live adjustment.

## Current wiring (as of this snapshot)
- **Two-injector MOSFET build (recommended):** Pin 9 → **one** 220 Ω resistor → other end branches to **both** MOSFET gates. Pin 10 not used. One flyback diode per injector (cathode to +12V, anode to drain). Injectors: pin 1 to +12V, pin 2 to MOSFET drain.
- **Two pots:** A0 = pulse width (1–8 ms), A1 = cycle period (25–100 ms). Each pot: 5V and GND on outer legs, wiper to A0 or A1. Supplied from Arduino 5V.
- **Wire colors (reference):** GND — Green; A0 — Orange/White; A1 — Green/White.
- **Common GND:** Arduino GND and 12V supply negative must be connected.

## Files in this folder
| File | Purpose |
|------|--------|
| `injector_pulser.ino` | Arduino sketch. Set `NUM_INJECTORS` = 1 or 2. |
| `README.txt` | Full wiring, parts, safe build, pots, relay option. |
| `SCHEMATIC.txt` | ASCII schematics for all 4 options (relay/MOSFET, 1 or 2 injectors). |
| `PARTS_LIST_EMAIL.txt` | Parts list for MOSFET (and relay) build. |
| `schematic_3_one_injector_mosfet.png` | One injector + MOSFET + pots. |
| `schematic_4_two_injectors_two_mosfets.png` | Two injectors, two MOSFETs, Pin 9 to both gates, pots. **Preferred diagram.** |
| `schematic_1_one_injector_relay.png` | One injector + relay (alternative). |
| `schematic_2_two_injectors_two_relays.png` | Two injectors + two relays (alternative). |

## Rules (Cursor)
Project rules live **in this folder**: `.cursor/rules/`. They apply when you open this project. Summary:
- **verify-schematic** — Check connections, one per pin, polarity, no layout change unless asked.
- **schematic-no-shorts-or-damage** — No shorts, no 12V on Arduino/pots, correct diode/MOSFET polarity.
- **schematic-all-parts-connected** — Every part shown, every pin connected.
- **do-not-change-style-user-wants-to-keep** — Don’t change style/design the user asked to keep.
- **refer-to-rules-after-each-input** — After each user message, consider and apply relevant rules.

## Quick start on another machine
1. Clone or copy this folder (rules are in `.cursor/rules/` inside it).
2. Open `injector_pulser.ino` in Arduino IDE; set `NUM_INJECTORS` if needed.
3. Wire per `README.txt` and `schematic_4_two_injectors_two_mosfets.png` (or schematic_3 for one injector).
4. Follow “VERIFY AND SAFE BUILD” in README before first power-up.
