#ifndef QRNG_h
#define QRNG_h

#include "photo_electric_effect.h"

class QRNG {
  private:
    // declare variables for random number generator
    pEE *myPEE;
    uint32_t count;
    uint8_t rawValue;
    uint8_t randomBit;
    uint8_t randomNumber;
    uint8_t randomSeed;

    uint8_t getFluctuation() {
      uint8_t ini_rawValue = myPEE->ptdValue();
      int count = 0;

      do {
        rawValue = myPEE->ptdValue();
        if (rawValue != ini_rawValue)
          return (count % 2 == 0) ? 1 : 0;
        else
          count++;
      } while(true);
    }

    uint8_t getTrueRandomBit() {
      uint8_t bit1 = getFluctuation() & 1;
      uint8_t bit2 = getFluctuation() & 1;
      return bit1 ^ bit2;  // XOR for better entropy
    }
    
  public:
    QRNG() {
      rawValue = 0;
      randomBit = 0;
      randomNumber = 0;
      randomSeed = 0;
      count = 0;
      myPEE = new pEE();
    }

    QRNG(uint8_t  x, uint8_t y) {
      rawValue = 0;
      randomBit = 0;
      randomNumber = 0;
      randomSeed = 0;
      count = 0;
      myPEE = new pEE(x, y);
    }

    void generateRandomNumber() {
      // for (int i = 0; i < 3; i++) {
      //   randomSeed = (randomSeed << 1) | getTrueRandomBit();
      // }
      // randomNumber = randomSeed + 1;
      // randomSeed = 0;
      for (int i = 0; i < 3; i++) {
        randomSeed = (randomSeed << 1) | getFluctuation();
      }
      randomNumber = randomSeed + 1;
      randomSeed = 0;
    }

    uint8_t getRand() {
      return randomNumber;
    }

    pEE* getPEE() {
      return myPEE;
    }
};

#endif