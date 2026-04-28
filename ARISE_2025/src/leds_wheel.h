#ifndef leds_wheel_h
#define leds_wheel_h


class Wheel {
  private: 
    uint8_t leds_Pin[8];
    unsigned int timeDelay;
    uint8_t reducedTime;
  public:
    Wheel() {
      for(uint8_t i = 0; i < sizeof(leds_Pin); i++)
        leds_Pin[i] = 0;
      timeDelay = 0;
      reducedTime = 0;
    }

    Wheel(uint8_t startPin, unsigned int timeDelay, uint8_t reducedTime) {
      for(uint8_t i = 0; i < sizeof(leds_Pin); i++, startPin++) {
        leds_Pin[i] = startPin;
        pinMode(leds_Pin[i], OUTPUT);
      }
      this->timeDelay = timeDelay;
      this->reducedTime = reducedTime;
    }

    void spinWheel(uint8_t chosenLED, uint8_t maxRotation) {
      uint8_t rotation = 0;
      uint8_t chosenPin = chosenLED + leds_Pin[0] - 1;
      // Flash LEDs wheel for random number of rotations
      do {
        flashLEDs();
        rotation++;
        reducedTime--;
      } while (rotation < maxRotation);

      // Flash each LED sequentially before the chosen LED 
      for (uint8_t curLED = leds_Pin[0]; curLED < chosenPin; curLED++) {
        digitalWrite(curLED, HIGH);
        delay(timeDelay += reducedTime);
        digitalWrite(curLED, LOW);
      }
      
      // Flash quickly to specify current LED
      quickFlash(chosenPin);
      reset();
    }

    //Flash each LED sequentially with increase time delay between - visualization of spinning wheel
    void flashLEDs() {
      for (int curLED = leds_Pin[0]; curLED <= leds_Pin[7]; curLED++) {
        digitalWrite(curLED, HIGH);
        delay(timeDelay += reducedTime);
        digitalWrite(curLED, LOW);
      }
    }

    void quickFlash(uint8_t pin) {
      digitalWrite(pin, HIGH);
      delay(200);
      digitalWrite(pin, LOW);
      delay(200);
      digitalWrite(pin, HIGH);
      delay(200);
      digitalWrite(pin, LOW);
      delay(200);
      digitalWrite(pin, HIGH);
      delay(200);
      digitalWrite(pin, LOW);
    }

    void reset() {
      timeDelay = 0;
      reducedTime = 10;
    }
};

#endif