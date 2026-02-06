================================================================================
TBI INJECTOR PULSER FOR ULTRASONIC CLEANING
1994 Chevy K1500 (5.7L TBI) and similar GM TBI injectors
================================================================================

Use this to automatically pulse your fuel injectors while they sit in an
ultrasonic cleaner. Pulsing helps the pintle move and helps the cleaning
solution and cavitation clear debris from the orifice and seat.

WIRING SCHEMATICS:
- SCHEMATIC.txt — All 4 options in ASCII (one/two injectors, relay/MOSFET).
- Before first power-up: see "VERIFY AND SAFE BUILD" below (checklist + staged test).
- Diagram images (this folder):
  3. schematic_3_one_injector_mosfet.png   — One injector, N-channel MOSFET (recommended)
  4. schematic_4_two_injectors_two_mosfets.png — Two injectors, two MOSFETs (recommended)
  1. schematic_1_one_injector_relay.png    — One injector, relay (alternative)
  2. schematic_2_two_injectors_two_relays.png — Two injectors, two relays (alternative)

================================================================================
MOSFET BUILD (RECOMMENDED)
================================================================================

Use N-channel logic-level MOSFETs — no moving parts, fast switching, no contact
bounce. One MOSFET per injector. Arduino drives the gate via a small resistor.

From the ELEGOO Mega 2560 R3 kit you have:
- Mega 2560 board + USB cable
- Breadboard and jumper wires
- Resistors 220R and 330R (use one per MOSFET gate)
- Female-to-male DuPont wires (handy for injector pigtails)

You need to add (not in the kit):
- 12V power supply, 1–2 A (for injectors; Arduino can stay on USB)
- N-channel logic-level MOSFET, 30V+, 5A+ per injector (e.g. IRLZ44N, FQP30N06L)
- 1N4007 (or similar) flyback diode — 1 per injector (cathode to +12V, anode to drain)
- Gate resistor 220–470 ohm per MOSFET (kit has 220R, 330R)

For one injector: 1 MOSFET, 1 diode, 1 gate resistor. For two injectors: 2 MOSFETs,
2 diodes, 1 gate resistor (one 220R from Pin 9 branches to both MOSFET gates).
Sketch: set NUM_INJECTORS = 1 or 2; Pin 9 drives gate(s), Pin 10 unused in MOSFET build.

Optional: two potentiometers (e.g. 10k) to adjust pulse width and cycle period
without reflashing — see POTENTIOMETERS below.

================================================================================
IF YOU HAVE THE ELEGOO MEGA 2560 R3 ULTIMATE STARTER KIT (relay alternative)
================================================================================

From the kit you also have:
- 12V relay (optional; use if you prefer relay instead of MOSFET for one injector)

If using relay instead of MOSFET, you still need:
- 12V power supply, 1–2 A
- 1N4007 flyback diode — 1 per injector (across coil or injector)
- Second relay if pulsing both injectors with relays

================================================================================
PARTS NEEDED (FULL LIST — MOSFET BUILD)
================================================================================

- Arduino (Mega 2560, Uno, Nano, or compatible) — 5V logic
- 12V power supply (1–2 A capable; injectors draw ~1–2 A each when on)
- N-channel logic-level MOSFET: 30V+, 5A+ (e.g. IRLZ44N, FQP30N06L) — one per injector
- 1N4007 (or similar) flyback diode per injector (cathode to +12V side of load)
- Gate resistor 220–470 ohm per MOSFET (kit has 220R, 330R)
- Optional: 2× potentiometers 10k linear (A0 = pulse width, A1 = cycle period)
- Jumper wires; optional: injector connector pigtails for easy clip-on

Use one MOSFET per injector. For both TBI injectors at once, use two MOSFETs
driven from Pin 9 only (one 220R to both gates). Alternative: relay — see RELAY WIRING below.

================================================================================
WIRING (12V COMMON-POSITIVE / ARDUINO DRIVES GROUND SIDE)
================================================================================

The injector does NOT connect directly to ground. It only reaches ground
through the MOSFET when the MOSFET is ON.

CURRENT PATH (when Arduino pin is HIGH and MOSFET is ON):
  +12V supply → injector pin 1 → injector (solenoid coil) → injector pin 2
  → MOSFET DRAIN → MOSFET SOURCE → GND

So: injector pin 1 = always at +12V. Injector pin 2 = connected to the
MOSFET drain. The MOSFET source is what goes to ground. When the gate is
HIGH, the MOSFET turns on and connects drain to source, so injector pin 2
is effectively pulled to ground and current flows. When the gate is LOW,
the MOSFET is off and no current flows (injector is not grounded).

INJECTOR (two pins):
  Pin 1 — to +12V (from your 12V supply)
  Pin 2 — to MOSFET drain (D) only. Do not connect pin 2 to ground directly.
  Ground is reached only via: pin 2 → drain → source → GND (when MOSFET on).

ARDUINO:
  Pin 9 — to MOSFET gate(s) via one 220–470 ohm resistor (for two injectors,
          other side of resistor branches to both MOSFET gates)
  Pin 10 — not used for MOSFET build (both injectors from Pin 9)
  A0 — potentiometer wiper for pulse width (optional; see POTENTIOMETERS)
  A1 — potentiometer wiper for cycle period (optional)
  GND — must be tied to 12V supply ground (common ground)

FLYBACK DIODE (one per injector) — across the injector coil.
  • +12V is supplied to: the diode CATHODE and one side of the injector (pin 1).
  • The other side of the injector (pin 2), the MOSFET DRAIN (D), and the
    diode ANODE are all connected together.
  So the diode is in parallel with the injector coil: cathode and pin 1 at
  +12V; anode and pin 2 at the drain. When the injector turns off, the coil's
  kickback can flow anode → cathode back toward +12V, protecting the MOSFET.

MOSFET WIRING (one injector) — two nodes only:

  NODE A (+12V) — tie together, do NOT connect to ground:
    • +12V supply positive
    • Diode CATHODE (bar end)
    • Injector pin 1 only (one side of the coil)

  NODE B (drain) — tie together; this node reaches ground only via the MOSFET:
    • Injector pin 2 only (the other side of the coil)
    • Diode ANODE
    • MOSFET drain (D)

  So: +12V is on ONE terminal of the injector (pin 1). The OTHER terminal
  (pin 2) goes to the drain. Never connect both injector terminals to +12V.
  Current flows 12V → pin 1 → coil → pin 2 → drain → source → GND when MOSFET is on.

  Why the diode does NOT short the injector: When the MOSFET is ON, the drain
  is near 0V. The diode has anode at drain (0V) and cathode at +12V, so it is
  REVERSE biased—no current through the diode. All current goes through the
  injector. The diode only conducts during the brief kickback when the MOSFET
  turns off (drain spikes positive); then it clamps the spike and protects the MOSFET.

  Then: MOSFET source (S) to ground. MOSFET gate (G) via 220–470 ohm to Arduino pin 9.
  Arduino GND and 12V supply negative (ground) must be tied together.

  So the diode is only across the injector coil: one end (cathode) on the +12V node
  with pin 1, the other end (anode) on the drain node with pin 2. Nothing on the
  +12V node goes to ground.

  Important: Use a logic-level MOSFET so 5V from the Arduino fully turns it on.
  IRLZ44N, FQP30N06L, IRL540N are good choices. Tie Arduino GND to 12V supply GND.

  For two injectors: same pattern for injector 2 — drain, source; gate of each
  MOSFET connects to the same node (other side of the single 220R from Pin 9).
  One diode per injector (cathode to +12V, anode to that MOSFET drain).

RELAY WIRING (alternative — one injector):
  +12V supply — injector pin 1
  Injector pin 2 — relay COM (common)
  Relay NO (normally open) — ground
  Relay coil: one side to +12V, other side to Arduino pin 9 (Arduino drives
  the coil to ground when pin 9 is HIGH). Put a flyback diode across the
  relay coil (cathode to +12V side of coil, anode to pin 9 side). If the
  kit relay is 5V coil, use +5V (e.g. Arduino 5V) for the coil instead of 12V.
  For two injectors, use a second relay on pin 10.

================================================================================
POWER
================================================================================

- Run the Arduino from a USB wall wart (or PC or phone charger). The Arduino’s
  5V pin then supplies the potentiometers; no extra supply needed for the pots.
- Alternatively, power the Arduino from the same 12V supply via a 5V regulator
  (e.g. 7805 or buck module); the 5V pin still feeds the pots.
- Do NOT connect vehicle battery or vehicle wiring to the injectors during
  bench cleaning. Use a separate 12V bench supply (1–2 A is enough for one
  or two TBI injectors).

================================================================================
POTENTIOMETERS (adjust pulse width and rate without reflashing)
================================================================================

Two potentiometers (e.g. 10k linear) let you adjust pulse width and cycle
period while the unit runs. ELEGOO kit often includes 10k pots.

Wiring per pot (same for both):
  • One outer leg → Arduino 5V pin (pots are supplied by the Arduino)
  • Other outer leg → Arduino GND
  • Wiper (middle leg) → Arduino A0 (pulse width) or A1 (cycle period)

Wire colors (for reference):
  • Grounds (Arduino GND, 12V negative, pot outer leg) — Green
  • A0 (pulse width pot wiper) — Orange/White
  • A1 (cycle period pot wiper) — Green/White

When the Arduino is powered by a USB wall wart, the 5V pin provides power for
the pots. Two 10k pots draw only about 1 mA total — well within the Arduino’s
5V output capability. No separate supply needed for the pots.

Ranges (set by the sketch):
  • A0 (pulse width): 1 ms (min) to 8 ms (max) — turn pot to vary.
  • A1 (cycle period): 25 ms to 100 ms — full ON+OFF cycle time; higher = slower
    pulse rate. Period is always kept greater than pulse width.

If you do not install pots: leave A0 and A1 unconnected (readings will be
noisy). For predictable behavior without pots, you can tie A0/A1 to GND (min)
or 5V (max), or add back fixed PULSE_WIDTH_MS/CYCLE_PERIOD_MS in code.

================================================================================
SETTINGS IN THE SKETCH
================================================================================

Edit at the top of injector_pulser.ino:

  NUM_INJECTORS — 1 or 2. Use 2 to pulse both TBI injectors together.

Pulse width and cycle period are set by potentiometers A0 and A1 (see above).
If you prefer fixed values without pots, you can modify the map() ranges or
use defaults in the sketch.

================================================================================
ULTRASONIC CLEANING TIPS
================================================================================

- Use a cleaning solution recommended for fuel injectors (e.g. dedicated
  injector cleaner or diluted simple solvent) in a small basket or tray
  so the injectors are fully submerged but the wiring stays dry.
- Run the ultrasonic cleaner as usual; the Arduino can sit outside the tank
  with only the injector bodies (and their pigtails) in the fluid.
- Typical cycle: 15–30 minutes with pulsing, then inspect and re-test.
- After cleaning, flush with clean solvent or alcohol and let dry before
  reinstalling. Replace O-rings if worn.

================================================================================
VERIFY AND SAFE BUILD (NO MAGIC SMOKE)
================================================================================

Circuit design is correct: 12V never goes to any Arduino pin. Only the MOSFET
drain sees the injector/12V side; the Arduino drives only the gate (through a
resistor). Follow these steps so nothing lets the smoke out.

BEFORE POWER — CHECKLIST
  [ ] 12V supply is for INJECTORS only. +12V goes ONLY to: injector pin 1,
      and diode CATHODE (bar end). Never to Arduino, pots, or gate resistor.
  [ ] Diode orientation: CATHODE (striped end) to +12V node. ANODE to MOSFET
      drain node. If you reverse the diode, you will short 12V to ground when
      the MOSFET turns on — instant damage.
  [ ] MOSFET pinout (TO-220, e.g. IRLZ44N, FQP30N06L): facing the flat side,
      pins down: LEFT = Gate, MIDDLE = Drain, RIGHT = Source. Drain goes to
      injector pin 2 and diode anode. Source goes to GND. Gate to 220R to
      Arduino. Wrong pinout can destroy the MOSFET or Arduino.
  [ ] Common GND: Arduino GND and 12V supply negative MUST be connected
      together (one wire between them). Otherwise the circuit won’t work and
      you may get odd voltages.
  [ ] Pots: only Arduino 5V and GND to outer legs, wiper to A0 or A1. No 12V
      on the pots.

STAGED BUILD AND TEST (recommended)

  Stage 1 — Arduino + pots only (no 12V, no MOSFET, no injector)
    • Power Arduino from USB. Wire both pots (5V, GND, wiper to A0, A1).
    • Upload the sketch. Nothing should get hot. Turn pots and confirm the
      sketch runs (you can add a Serial.print of pulseWidthMs/cyclePeriodMs
      temporarily to verify, or just let it run).
    • Disconnect USB when done.

  Stage 2 — Add MOSFET(s) and gate resistor(s), still NO 12V and NO injector
    • Wire: Arduino GND to breadboard GND. Pin 9 → 220R → MOSFET1 Gate.
      MOSFET1 Source → GND. Leave Drain unconnected (or connect to nothing).
      For two injectors: same Pin 9 → 220R → branch to MOSFET1 Gate and MOSFET2
      Gate; MOSFET2 Source → GND.
    • Power Arduino from USB only. Upload sketch. With a multimeter on DC V:
      measure from MOSFET Gate to GND — you should see it alternate (0V / ~5V)
      as the sketch pulses. Or put an LED (with 330R in series) from Gate to
      GND (cathode to GND): it should blink. Drain still unconnected.
    • If Gate toggles correctly, the low-side drive is good. Power off.

  Stage 3 — Add 12V supply and injector(s)
    • Double-check diode: cathode to +12V, anode to drain. Injector pin 1 to
      +12V; injector pin 2 to drain (and diode anode). MOSFET source to GND.
    • Connect Arduino GND to 12V supply negative (common ground).
    • Set 12V supply to 0V or off. Connect its + to the +12V node (injector
      pin 1, diode cathode). Connect 12V negative to GND strip.
    • Power Arduino from USB. Then turn 12V supply on (1–2 A limit is fine).
    • Upload sketch (if not already). You should hear the injector(s) click
      each pulse. If no click, power off and recheck wiring; do not leave 12V
      on with a mistake.

DO NOT
  • Connect 12V to any Arduino pin, breadboard row that has an Arduino wire,
    or to the potentiometers.
  • Install the flyback diode backwards (anode to +12V = short when MOSFET on).
  • Swap MOSFET drain and source (wrong pinout).
  • Omit the common ground between Arduino and 12V supply.

================================================================================
QUICK TEST (NO FLUID)
================================================================================

After completing the safe build above: with 12V and Arduino connected and
injectors NOT submerged, upload the sketch and listen for a light click each
cycle. If you have two injectors and NUM_INJECTORS = 2, both should click in
sync. If no click, check wiring, 12V, and that the injector isn’t stuck.

================================================================================
