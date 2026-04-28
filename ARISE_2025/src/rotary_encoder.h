#ifndef rotary_encoder_h
#define rotary_encoder_h


class R_Encoder {
  private:
    static volatile int counter;
    static uint8_t A_Pin;
    static uint8_t B_Pin;
    uint8_t buttonPin;

  public:

    R_Encoder() {
      counter = 0;
      A_Pin = 0;
      B_Pin = 0;
      buttonPin = 0;
    }

    R_Encoder(uint8_t pinA, uint8_t pinB, uint8_t buttonP) {
      counter = 0;
      A_Pin = pinA;
      B_Pin = pinB;
      buttonPin = buttonP;
      pinMode(A_Pin, INPUT_PULLUP);
      pinMode(B_Pin, INPUT_PULLUP);
      pinMode(buttonPin, INPUT);
      attachInterrupt(digitalPinToInterrupt(A_Pin), read_encoder, CHANGE);
      attachInterrupt(digitalPinToInterrupt(B_Pin), read_encoder, CHANGE);
    }

    static void read_encoder() {
      // Encoder interrupt routine for both pins. Updates counter
      // if they are valid and have rotated a full indent
      static uint8_t old_AB = 3;  // Lookup table index
      static int8_t encval = 0;   // Encoder value  
      static const int8_t enc_states[]  = {0,-1,1,0,1,0,0,-1,-1,0,0,1,0,1,-1,0}; // Lookup table

      old_AB <<=2;  // Remember previous state
      if (digitalRead(A_Pin)) old_AB |= 0x02; // Add current state of pin A
      if (digitalRead(B_Pin)) old_AB |= 0x01; // Add current state of pin B
      //if (digitalRead(buttonPin)) buttonState = !buttonState;

      encval += enc_states[( old_AB & 0x0f )];
      // Update counter if encoder has rotated a full indent, that is at least 4 steps
      if ( encval > 3 ) {        // Four steps forward
        counter++;
        encval = 0;
      }
      else if ( encval < -3 ) {        // Four steps backward
        counter--;
        encval = 0;
      }
    }

    int readCounter() {
      return counter;
    }

    static int writeCounter(volatile int newCounter) {
      counter = newCounter;
    }

    uint8_t readPin() {
      return buttonPin;
    }
};

volatile int R_Encoder::counter = 0;
uint8_t R_Encoder::A_Pin = -1;
uint8_t R_Encoder::B_Pin = -1;

#endif
