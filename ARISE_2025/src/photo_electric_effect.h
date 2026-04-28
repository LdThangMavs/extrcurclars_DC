#ifndef photo_electric_effect_h
#define photo_electric_effect_h


class pEE {
  private:
    uint8_t laserPin;
    uint8_t ptdPin;

  public:
    pEE() {
      laserPin = -1;
      ptdPin = -1;
    }

    pEE(uint8_t  x, uint8_t y) {
      laserPin = x;
      ptdPin = y;
    }

    void initialize() {
      pinMode(laserPin, OUTPUT);
      pinMode(ptdPin, OUTPUT);
    }

    uint16_t ptdValue()  {
      return analogRead(ptdPin);
    }

    uint8_t readPin() {
      return laserPin;
    }

    void onLaser() {
      digitalWrite(laserPin, HIGH);
    }

    void offLaser() {
      digitalWrite(laserPin, LOW);
    }
};

#endif
