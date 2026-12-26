// 1. Pin Definitions
const int ledPin = 13;
const int buttonPin = 2;

// 2. Game State Tracking (0 = Waiting, 1 = React Now, 2 = Cooldown)
int state = 0;

// 3. Timing & Score Variables
unsigned long stateStartTime = 0;
unsigned long randomWait = 0;
unsigned long bestTime = 999999;

// 4. Button Debouncing Variables
int lastButtonState = HIGH;
int buttonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  randomSeed(analogRead(A0));

  Serial.println("=== REACTION TIMER GAME ===");
  startNewRound(millis());
}

void loop() {
  unsigned long currentMillis = millis();
  bool buttonPressed = checkButtonPress(currentMillis);

  // State 0: Waiting for the LED to turn ON
  if (state == 0) {
    if (buttonPressed) {
      Serial.println("TOO EARLY! Penalty! Restarting round...");
      blinkPenalty();
      startNewRound(millis());
    } else if (currentMillis - stateStartTime >= randomWait) {
      digitalWrite(ledPin, HIGH);
      stateStartTime = currentMillis;
      state = 1;
      Serial.println("GO! Press the button NOW!");
    }
  }
  // State 1: LED is ON, waiting for player to react
  else if (state == 1) {
    if (buttonPressed) {
      unsigned long reactionTime = currentMillis - stateStartTime;
      digitalWrite(ledPin, LOW);

      Serial.print("Your reaction time: ");
      Serial.print(reactionTime);
      Serial.println(" ms");

      if (reactionTime < bestTime) {
        bestTime = reactionTime;
        Serial.println("NEW BEST SCORE!");
      } else {
        Serial.print("Best score to beat: ");
        Serial.print(bestTime);
        Serial.println(" ms");
      }

      stateStartTime = currentMillis;
      state = 2;
    }
  }
  // State 2: Short cooldown before next round
  else if (state == 2) {
    if (currentMillis - stateStartTime >= 2000) {
      startNewRound(currentMillis);
    }
  }
}

// Helper 1: Starts a fresh round with a random delay
void startNewRound(unsigned long now) {
  digitalWrite(ledPin, LOW);
  randomWait = random(2000, 5000);
  stateStartTime = now;
  state = 0;
  Serial.println("\nWait for the LED...");
}

// Helper 2: Flashes LED rapidly 3 times as an early-press penalty
void blinkPenalty() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(ledPin, HIGH);
    delay(100);
    digitalWrite(ledPin, LOW);
    delay(100);
  }
}

// Helper 3: Debounces the button and returns true ONLY on a new press
bool checkButtonPress(unsigned long currentMillis) {
  int reading = digitalRead(buttonPin);
  bool pressed = false;

  if (reading != lastButtonState) {
    lastDebounceTime = currentMillis;
  }

  if ((currentMillis - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) {
        pressed = true;
      }
    }
  }

  lastButtonState = reading;
  return pressed;
}