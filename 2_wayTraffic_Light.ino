/*
  Project: Two-Way Traffic Light with Pedestrian Control
  Author: Rohan Bhardwaj

  Description:
  Non-blocking traffic light system using millis().
  Controls two directions (A & B) with pedestrian override.
*/

// Pin Definitions
const int greenLed_a = 8;
const int yellowLed_a = 9;
const int redLed_a = 10;
const int whiteLed_a = 11;

const int greenLed_b = 5;
const int yellowLed_b = 6;
const int redLed_b = 7;
const int whiteLed_b = 4;

const int button = 3;

// Button States
int buttonState = HIGH;
int lastButtonState = HIGH;

// Modes
bool pedestrianMode = false;

// Timing
unsigned long previousMillis = 0;
const unsigned long greenTime = 3000;
const unsigned long yellowTime = 1000;
const unsigned long allRedTime = 500;
const unsigned long whiteTime = 2000;

// Traffic State
int trafficState = 0;

void setup() {
  pinMode(greenLed_a, OUTPUT);
  pinMode(yellowLed_a, OUTPUT);
  pinMode(redLed_a, OUTPUT);
  pinMode(whiteLed_a, OUTPUT);

  pinMode(greenLed_b, OUTPUT);
  pinMode(yellowLed_b, OUTPUT);
  pinMode(redLed_b, OUTPUT);
  pinMode(whiteLed_b, OUTPUT);

  pinMode(button, INPUT_PULLUP);
}

void loop() {

  buttonState = digitalRead(button);

  // Detect button press
  if (buttonState == LOW && lastButtonState == HIGH) {
    pedestrianMode = true;
    previousMillis = millis();

    // Stop traffic
    digitalWrite(greenLed_a, LOW);
    digitalWrite(yellowLed_a, LOW);
    digitalWrite(redLed_a, HIGH);

    digitalWrite(greenLed_b, LOW);
    digitalWrite(yellowLed_b, LOW);
    digitalWrite(redLed_b, HIGH);

    // Pedestrian ON
    digitalWrite(whiteLed_a, HIGH);
    digitalWrite(whiteLed_b, HIGH);
  }

  // Pedestrian Mode
  if (pedestrianMode) {
    if (millis() - previousMillis >= whiteTime) {
      digitalWrite(whiteLed_a, LOW);
      digitalWrite(whiteLed_b, LOW);

      pedestrianMode = false;
      previousMillis = millis();
    }
  }

  // Traffic Mode
  else {

    switch (trafficState) {

      // ALL RED (buffer)
      case 0:
        digitalWrite(redLed_a, HIGH);
        digitalWrite(redLed_b, HIGH);
        digitalWrite(yellowLed_a, LOW);
        digitalWrite(yellowLed_b, LOW);
        digitalWrite(greenLed_a, LOW);
        digitalWrite(greenLed_b, LOW);

        if (millis() - previousMillis >= allRedTime) {
          trafficState = 1;
          previousMillis = millis();
        }
        break;

      // A: RED + YELLOW (prepare)
      case 1:
        digitalWrite(redLed_a, HIGH);
        digitalWrite(yellowLed_a, HIGH);
        digitalWrite(redLed_b, HIGH);

        if (millis() - previousMillis >= allRedTime) {
          trafficState = 2;
          previousMillis = millis();
          digitalWrite(redLed_a, LOW);
          digitalWrite(yellowLed_a, LOW);
        }
        break;

      // A: GREEN
      case 2:
        digitalWrite(greenLed_a, HIGH);
        digitalWrite(redLed_b, HIGH);
        
        if (millis() - previousMillis >= greenTime) {
          trafficState = 3;
          previousMillis = millis();
          digitalWrite(greenLed_a, LOW);
        }
        break;

      // A: YELLOW
      case 3:
        digitalWrite(yellowLed_a, HIGH);
        digitalWrite(redLed_b, HIGH);

        if (millis() - previousMillis >= yellowTime) {
          trafficState = 4;
          previousMillis = millis();
          digitalWrite(yellowLed_a, LOW);
        }
        break;

      // ALL RED
      case 4:
        digitalWrite(redLed_a, HIGH);
        digitalWrite(redLed_b, HIGH);

        if (millis() - previousMillis >= allRedTime) {
          trafficState = 5;
          previousMillis = millis();
        }
        break;

      // B: RED + YELLOW (prepare)
      case 5:
        digitalWrite(redLed_b, HIGH);
        digitalWrite(yellowLed_b, HIGH);
        digitalWrite(redLed_a, HIGH);

        if (millis() - previousMillis >= allRedTime) {
          trafficState = 6;
          previousMillis = millis();
          digitalWrite(redLed_b, LOW);
          digitalWrite(yellowLed_b, LOW);
        }
        break;

      // B: GREEN
      case 6:
        digitalWrite(greenLed_b, HIGH);
        digitalWrite(redLed_a, HIGH);
       
        if (millis() - previousMillis >= greenTime) {
          trafficState = 7;
          previousMillis = millis();
          digitalWrite(greenLed_b, LOW);
        }
        break;

      // B: YELLOW
      case 7:
        digitalWrite(yellowLed_b, HIGH);
        digitalWrite(redLed_a, HIGH);

        if (millis() - previousMillis >= yellowTime) {
          trafficState = 0;
          previousMillis = millis();
          digitalWrite(yellowLed_b, LOW);
        }
        break;
    }
  }

  lastButtonState = buttonState;
}
