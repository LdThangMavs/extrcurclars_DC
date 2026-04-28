#ifndef note_h
#define note_h

#include "pitches.h"

class Note {
  private:
    uint16_t note;
    uint8_t duration; // note durations: 4 = quarter note, 8 = eighth note, etc.:
    
  public:
    Note() {
      note = 0;
      duration = 0;
    }

    Note(uint16_t n, uint8_t d) {
      note = n;
      duration = d;
    }

    uint16_t getNote() {
      return note;
    }

    uint8_t getDuration() {
      return duration;
    }
};

#endif