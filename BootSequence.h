/*
This is the header file of our boot sequence which is used to test the led matrix to see if leds working.
*/

#ifndef BOOT_SEQUENCE_H
#define BOOT_SEQUENCE_H

#include <Arduino.h>
#include "LedMatrix.h" // import our LED Matrix object to draw

class BootSequence {
 public:
  bool isFinished() const; // return true once smile drawn
  void draw(LedMatrix &matrix) const; // draw a current state of our boot sequence matrix

};

#endif
