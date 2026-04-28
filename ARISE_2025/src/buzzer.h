#ifndef buzzer_h
#define buzzer_h

#include "Vector.h"
#include "note.h"

using namespace std;

class Buzzer {
  private:
    Vector<Note> song;
    uint8_t pin;

  public:
    Buzzer() {
      song.push_back(Note());
      pin = -1;
    }

    Buzzer(uint8_t p) {
      song.push_back(Note());
      pin = p;
    }

    Buzzer(Note s[], uint8_t p) {
      constructSong(s);
      pin = p;
    }

    uint8_t getPin() {
      return pin;
    }

    void constructSong(Note notes[]) {
      song.clear();
      for(uint8_t i; i < sizeof(notes); i++) 
        song.push_back(notes[i]);
    }

    Vector<Note> getSong() {
      return song;
    }

    void playMelody() {
      for (uint8_t i; i < song.size(); i++) {
        // to calculate the note duration, take one second divided by the note type.
        //e.g. quarter note = 1000 / 4, eighth note = 1000/8, etc.
        uint16_t noteDuration = 1000 / song[i].getDuration();
        tone(pin, song[i].getNote(), noteDuration);

        // to distinguish the notes, set a minimum time between them.
        // the note's duration + 30% seems to work well:
        delay(noteDuration * 1.30);
        // stop the tone playing:
        noTone(pin);
      }
    }
};

#endif