#include <Arduino.h>

#define LED_PIN 14
#define BUTTON_PIN 4

int currentHzMode = 0;
const int maxHzMode = 3;
unsigned long interval = 500;

unsigned long previousMillis = 0; 
bool ledStatus = LOW;

unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;
bool lastButtonState = HIGH;
bool button_state = HIGH;

  void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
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
        if (currentHzMode > maxHzMode) currentHzMode = 0;
      }
    }
  }
  lastButtonState = reading;
}

void loop() {
  checkButton();
  if (currentHzMode == 0) interval = 500;
  else if (currentHzMode == 1) interval = 250;
  else if (currentHzMode == 2) interval = 100;
  else interval = 50;

  unsigned long currentMillis = millis();
  
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    ledStatus = !ledStatus;
    digitalWrite(LED_PIN, ledStatus);
  }
}