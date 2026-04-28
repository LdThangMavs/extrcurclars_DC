#ifndef hardware_h
#define hardware_h

#include "buzzer.h"
#include "leds_wheel.h"
#include "rotary_encoder.h"
#include "screen.h"
#include "QRNG.h"

class Hardware {

  public:
    Screen *oled;    // declare an SSD1306 display object connected to I2C
    R_Encoder *knob; // declare rotary encoder object
    Buzzer *audio;   // declare buzzer object
    Wheel *LEDs;     // declare leds wheel object
    QRNG *randGen;   // declare random number generator object

    Hardware() {
      //Screen(128, 64), R_Encoder(2, 3, 12), Buzzer(13), Wheel(4, 100, 10), QRNG(1, A0)
      oled = new Screen(128, 64);
      knob = new R_Encoder(2, 3, 12);
      audio = new Buzzer(13);
      LEDs = new Wheel(4, 100, 10);
      randGen = new QRNG(1, A0);
    }

    void initialize() {
      // Configurate oled object
      oled->initialize();

      // Configurate QRNG object
      randGen->getPEE()->initialize();
      
      // Testing audio system
      audio->playMelody();
    }

};

#endif