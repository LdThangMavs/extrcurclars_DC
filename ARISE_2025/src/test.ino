#include "hardware.h"
#include "menu.h"

Hardware fortuneWheel;
const char* menuList[] = {"Experiment", "Game", "Cryptography", "Settings"};
Menu menu(menuList);
int buttonState = 0;


void setup() {
  fortuneWheel.initialize();
  Serial.begin(9600);
}

void loop() {

  buttonState = digitalRead(12);  // Read the state of the button

  if (buttonState == HIGH) {
    Serial.println("Button is pressed");
  } else {
    Serial.println("Button is not pressed");
  }

  delay(500);  // Wait for 500ms to avoid flooding the Serial Monitor
}


