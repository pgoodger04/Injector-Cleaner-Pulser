/*
 * TBI Injector Pulser for Ultrasonic Cleaning
 * 1994 Chevy K1500 (5.7L TBI) - and similar GM TBI injectors
 *
 * Compatible: Arduino Mega 2560 (e.g. ELEGOO Mega R3 kit), Uno, Nano.
 * Pulses injector(s) at a set rate and pulse width while submerged
 * in cleaning solution. Use with 12V supply; drive injectors via
 * N-channel MOSFET (or relay — see README). One MOSFET per injector. Wiring: one injector: Pin 9 → 220R → gate. Two injectors: Pin 9 → one 220R → both gates (Pin 10 unused).
 *
 * Potentiometers (optional): A0 = pulse width (1–8 ms), A1 = cycle period (25–100 ms).
 * Wire each pot: outer legs to 5V and GND, wiper to A0 or A1.
 */

// --- CONFIGURATION ---
const int NUM_INJECTORS = 2;             // 1 or 2 (TBI has 2 injectors)

// Arduino pin(s) driving the injector driver (relay/MOSFET)
const int INJECTOR_PIN_1 = 9;
const int INJECTOR_PIN_2 = 10;

// Potentiometers: analog pins (A0, A1). Wire each: 5V, GND, wiper → A0 or A1.
const int POT_PULSE_WIDTH  = A0;        // Pulse width pot → 1–8 ms
const int POT_CYCLE_PERIOD = A1;        // Cycle period pot → 25–100 ms

// --- No need to edit below ---
void setup() {
  pinMode(INJECTOR_PIN_1, OUTPUT);
  digitalWrite(INJECTOR_PIN_1, LOW);
  if (NUM_INJECTORS >= 2) {
    pinMode(INJECTOR_PIN_2, OUTPUT);
    digitalWrite(INJECTOR_PIN_2, LOW);
  }
  // A0, A1 are analog inputs (default on Arduino); no pinMode needed for analogRead
}

void loop() {
  // Read potentiometers and map to pulse width and cycle period
  unsigned int pulseWidthMs  = map(analogRead(POT_PULSE_WIDTH),  0, 1023, 1, 8);   // 1–8 ms
  unsigned int cyclePeriodMs = map(analogRead(POT_CYCLE_PERIOD), 0, 1023, 25, 100); // 25–100 ms

  // If pots not connected, analogRead can be noisy; optional: smooth or use defaults
  // Here we use raw read; for stable "no pot" behavior you could check for mid-range and use defaults
  if (cyclePeriodMs <= pulseWidthMs) {
    cyclePeriodMs = pulseWidthMs + 10;  // Ensure period > pulse width (min 10 ms off)
  }
  unsigned int offTimeMs = cyclePeriodMs - pulseWidthMs;

  // Turn injector(s) ON
  digitalWrite(INJECTOR_PIN_1, HIGH);
  if (NUM_INJECTORS >= 2) {
    digitalWrite(INJECTOR_PIN_2, HIGH);
  }
  delay(pulseWidthMs);

  // Turn injector(s) OFF
  digitalWrite(INJECTOR_PIN_1, LOW);
  if (NUM_INJECTORS >= 2) {
    digitalWrite(INJECTOR_PIN_2, LOW);
  }
  delay(offTimeMs);
}
