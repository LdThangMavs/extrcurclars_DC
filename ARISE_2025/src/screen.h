#ifndef screen_h
#define screen_h


#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>


class Screen {
  private: 
    uint8_t SCREEN_WIDTH; // OLED display width,  in pixels
    uint8_t SCREEN_HEIGHT; // OLED display height, in pixels
    Adafruit_SSD1306 oled;

  public: 
    Screen() {
      SCREEN_WIDTH = 64;
      SCREEN_HEIGHT = 64;
      oled = Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
    }

    Screen(uint8_t w, uint8_t h) {
      SCREEN_WIDTH = w;
      SCREEN_HEIGHT = h;
      oled = Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
    }

    void initialize() {
      if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("SSD1306 allocation failed"));
        while (true);
      }
      delay(2000); // wait for initializing
      oled.clearDisplay(); // clear display

      oled.setTextSize(1);          // text size
      oled.setTextColor(WHITE);     // text color
      oled.setCursor(25, 25);        // position to display
      oled.println("Preparing..."); // text to display
      oled.display();               // show on OLED
    }

    template <typename T>
    boolean display(T text, int x, int y) {
      oled.clearDisplay();
      oled.setCursor(x, y); 
      oled.println(text);
      oled.display();
      return true;
    }

    template <typename T>
    boolean display(T text) {
      oled.clearDisplay();
      oled.setCursor(10, 10); 
      oled.println(text);
      oled.display();
      return true;
    }
};

#endif