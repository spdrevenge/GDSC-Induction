# Task 1: SOS Beacon with a Mode Button

> **GDSC Embedded Inductions — Beginner Track**

##  Task Description (From GDSC Form)
> One LED and one button. The LED blinks an SOS pattern in Morse, and pressing the button cycles through modes: **SOS**, **slow blink**, **fast blink**, **off**. The code must use `millis()`, not `delay()`.

---

##  Aim of the Project
To build a non-blocking, multitasking LED beacon on an Arduino Uno that continuously blinks patterns (including the international Morse code SOS distress signal) while remaining instantly responsive to a mode-switching push button.

---

## Components Used
* **1 × Arduino Uno** (simulated in Wokwi)
* **1 × Red LED**
* ** 1 × 220 Ω Resistor** (current limiting)
* **1 × 4-Terminal Push Button** (green)
* **Jumper Wires**

---

##  Circuit Diagram & Connections

![ Wokwi Circuit Diagram](image.png)



| Component | Terminal / Pin | Arduino Uno Pin | Notes |
| :--- | :--- | :--- | :--- |
| **LED** | Anode (`+` / long leg) | Via **220 Ω resistor** $\rightarrow$ **Digital Pin 13** | Output signal (`HIGH` / `LOW`) |
| **LED** | Cathode (`-` / short leg) | **GND** | Completes the circuit |
| **Push Button** | Bottom-right (`2.r`) | **Digital Pin 2** | Uses internal `INPUT_PULLUP` |
| **Push Button** | Top-left (`1.l`) | **GND** | Wired diagonally to avoid shorting |

---

##  How It Works

### 1. SOS Morse Code Timing
All durations are based on a base time unit of $u = 200\text{ ms}$:
* **Dot (`.`):** ON for $1\text{ unit}$ ($200\text{ ms}$)
* **Dash (`-`):** ON for $3\text{ units}$ ($600\text{ ms}$)
* **Intra-character gap (between dots/dashes):** OFF for $1\text{ unit}$ ($200\text{ ms}$)
* **Letter gap (S $\rightarrow$ O $\rightarrow$ S):** OFF for $3\text{ units}$ ($600\text{ ms}$)
* **Word gap (before repeating):** OFF for $7\text{ units}$ ($1400\text{ ms}$)

Pattern sequence: `... --- ...` (18 alternating ON/OFF steps stored in `sosPattern[]`).

### 2. Modes (Cycled via Button Press)
Pressing the button cycles `mode` through `0 → 1 → 2 → 3 → 0` using the modulo operator (`mode = (mode + 1) % 4;`):
* **Mode 0:** SOS Morse Code (default on startup)
* **Mode 1:** Slow Blink ($1000\text{ ms}$ ON / $1000\text{ ms}$ OFF)
* **Mode 2:** Fast Blink ($150\text{ ms}$ ON / $150\text{ ms}$ OFF)
* **Mode 3:** Off (`LOW`)

### 3. Key Embedded Concepts Used
* **Non-blocking Timing (`millis()`):** Replaces `delay()` so the microcontroller can check the button thousands of times per second while simultaneously timing the LED.
* **Internal Pull-Up Resistor (`INPUT_PULLUP`):** Keeps Pin 2 safely at `HIGH` (5V) when unpressed and reads `LOW` (0V) when pressed, eliminating the need for an external pull-up resistor.
* **Software Debouncing:** Filters out mechanical button bounce by requiring the signal to stay steady for `50 ms` before registering a press.
* **Dynamic Array Length:** Uses `sizeof(sosPattern) / sizeof(sosPattern[0])` to calculate the number of steps automatically.

---



## Practical Video
<video controls src="Video Project-1.mp4" title="Practical Demonstration"></video>





## Source Code (`sketch.ino`)

```cpp
const int ledPin = 13;
const int buttonPin = 2;

// Modes: 0 = SOS, 1 = Slow Blink, 2 = Fast Blink, 3 = Off
int mode = 0;

// Debouncing variables
int lastButtonState = HIGH;
int buttonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

// Timing variables
unsigned long previousMillis = 0;
bool ledState = LOW;

// SOS Timing array (in ms, assuming 1 unit = 200ms)
// Even indices = LED ON duration, Odd indices = LED OFF duration
const int sosPattern[] = {
  200, 200, 200, 200, 200, 600,   // S: dot, gap, dot, gap, dot, letter gap
  600, 200, 600, 200, 600, 600,   // O: dash, gap, dash, gap, dash, letter gap
  200, 200, 200, 200, 200, 1400   // S: dot, gap, dot, gap, dot, word gap
};
const int sosLength = sizeof(sosPattern) / sizeof(sosPattern[0]);
int sosStep = 0;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // Button reads LOW when pressed

  // Turn the LED ON immediately so the 1st dot of SOS isn't skipped
  ledState = HIGH;
  digitalWrite(ledPin, ledState);
  previousMillis = millis();
}

void loop() {
  unsigned long currentMillis = millis();

  // --- 1. Handle Button Press with Debouncing ---
  int reading = digitalRead(buttonPin);
  if (reading != lastButtonState) {
    lastDebounceTime = currentMillis;
  }

  if ((currentMillis - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) { // Button was just pressed
        mode = (mode + 1) % 4;  // Cycle 0 -> 1 -> 2 -> 3 -> 0
        // Reset LED state when changing modes
        sosStep = 0;
        previousMillis = currentMillis;
        ledState = (mode == 3) ? LOW : HIGH;
        digitalWrite(ledPin, ledState);
      }
    }
  }
  lastButtonState = reading;

  // --- 2. Execute Current Mode ---
  switch (mode) {
    case 0: // SOS Mode
      if (currentMillis - previousMillis >= sosPattern[sosStep]) {
        previousMillis = currentMillis;
        sosStep = (sosStep + 1) % sosLength;
        // Even step = ON, Odd step = OFF
        digitalWrite(ledPin, (sosStep % 2 == 0) ? HIGH : LOW);
      }
      break;

    case 1: // Slow Blink (1 second on, 1 second off)
      if (currentMillis - previousMillis >= 1000) {
        previousMillis = currentMillis;
        ledState = !ledState;
        digitalWrite(ledPin, ledState);
      }
      break;

    case 2: // Fast Blink (150ms on, 150ms off)
      if (currentMillis - previousMillis >= 150) {
        previousMillis = currentMillis;
        ledState = !ledState;
        digitalWrite(ledPin, ledState);
      }
      break;

    case 3: // Off
      digitalWrite(ledPin, LOW);
      break;
  }
}
```

---

##  Challenges Faced & Solutions
1. **Skipped First Dot on Startup:** Initially, the first `S` only showed 2 blinks instead of 3 because the LED started `LOW` during step `0`. Initializing `ledState = HIGH`, writing it to `ledPin`, and setting `previousMillis = millis()` in `setup()` fixed this.
2. **Button Wiring (4-Terminal Push Button):** In Wokwi, the top two pins and bottom two pins are internally paired. Wiring diagonally (`1.l` to `GND`, `2.r` to `Pin 2`) ensured the button worked properly instead of staying permanently shorted.
3. **Mechanical Bounce:** Adding a 50 ms non-blocking debounce filter prevented a single click from skipping multiple modes.

---

##  Submission Links

*  [**Demo Video (YouTube Unlisted, ≥ 1 min):**](https://youtu.be/XJ-1-lkyyoE)
*  [**Wokwi Simulation:**](https://www.arduino.cc/reference/en/language/functions/time/millis/)
*  [**GitHub Repository:**](https://github.com/spdrevenge/GDSC-Induction/tree/SOS-Task)

---

##  References
* [Arduino `millis()` Documentation](https://www.arduino.cc/reference/en/language/functions/time/millis/)
* [International Morse Code Timing Standards](https://en.wikipedia.org/wiki/Morse_code)
* [Wokwi Arduino Simulator](https://wokwi.com/)