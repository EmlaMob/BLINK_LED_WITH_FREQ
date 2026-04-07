#include <Arduino.h>
#define LED_PIN 14
#define BUTTON_PIN 4

int currentHzMode = 0;
const int maxHzMode = 3;
unsigned long previousMillis = 0;
bool ledStatus = LOW;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;
bool lastButtonState = HIGH;
bool button_state = HIGH;

void setup() {
pinMode(LED_PIN, OUTPUT);
pinMode(BUTTON_PIN, INPUT_PULLUP);
Serial.begin(115200);
}

void checkButton() {
bool reading = digitalRead(BUTTON_PIN);
if (reading != lastButtonState) {
  lastDebounceTime = millis();
}
if ((millis() - lastDebounceTime) > debounceDelay) {
  if (reading != button_state) {
    button_state = reading;
    if (button_state == LOW) {
      currentHzMode++;
      if (currentHzMode > maxHzMode) {
        currentHzMode = 0;
      }
      Serial.print("Mode: ");
      Serial.println(currentHzMode);
    }
  }
}
lastButtonState = reading;
}

void loop() {
  checkButton();
  long hertz = 0;
  switch (currentHzMode) {
    case 0: hertz = 500; break;
    case 1: hertz = 250;  break;
    case 2: hertz = 100;  break;
    case 3: hertz = 50;  break;
  }

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= hertz) {
    previousMillis = currentMillis;
    ledStatus = !ledStatus;
    digitalWrite(LED_PIN, ledStatus);
  }
}