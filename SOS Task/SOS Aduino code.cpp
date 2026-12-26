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