#ifndef menu_h
#define menu_h

const uint8_t MAX_MENU_ELEMENTS = 5;

class Menu {
  private:
    const char* layout[MAX_MENU_ELEMENTS];
    boolean flag = false;

  public:

    Menu() {
      for(int i = 0; i < MAX_MENU_ELEMENTS; i++)
        layout[i] = "";
    }

    Menu(const char* Layout[]) {
      for(int i = 0; i < 4; i++)
        layout[i] = Layout[i];
    }

    void display(Screen* oled, R_Encoder* knob) {
      int16_t state = knob->readCounter();  // Initialize 
      do {
        if (state > 3) {
          state = 0;
          knob->writeCounter(0);
        }
        else if (state < 0) {
          state = 3;
          knob->writeCounter(3);
        }

        if (digitalRead(knob->readPin()) == HIGH) {
          flag = true;
          selection(oled, state);
        }

        oled->display(digitalRead(knob->readPin()), 25, 25);
        state = knob->readCounter();   // Read again for next 
      } while(true);   
    }

    void selection(Screen* oled, int16_t state) {
      switch(state) {
        case 0:
          displayExperiment(oled);
          break;
        case 1:
          displayGame(oled);
          break;
        case 2:
          displayCrypto(oled);
          break;
        case 3: 
          displaySetting(oled);
          break;
      }
    }

    void displayExperiment(Screen* oled) {
      do {
        oled->display("In experiment mode!", 5, 25);
      } while(true);
    }

    void displayGame(Screen* oled) {
      do {
        oled->display("In game mode!", 5, 25);
      } while(true);
    }

    void displayCrypto(Screen* oled) {
      do {
        oled->display("In crypto mode!", 5, 25);
      } while(true);
    } 

    void displaySetting(Screen* oled) {
      do {
        oled->display("In setting mode!", 5, 25);
      } while(true);
    } 

};

#endif