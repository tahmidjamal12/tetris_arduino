/*
This Header file is for the LED Matrix object
*/
#ifndef LED_MATRIX_H // this is flag that needs to be defined for the compilier to know this header file has been included
#define LED_MATRIX_H

#include <Arduino.h>

const byte NUM_ROWS = 8; // rows
const byte NUM_COLS = 8;  // cols

class LedMatrix {
 public:
  void start(); // we call this on inital powerup to turn all LED's off and set pin modes

  void clear(); // we clear all 64 leds at once
  void setLed(byte col, byte row, bool isOn); // we set the led at [col][row] to on or off
  void setRow(byte row, byte columnCode);  // we have a 8-bit number representing the state of the entire row, and we set it all at once
  void refresh(); // we refresh the display by turning every led on/off using the matrix mapping            

 private:
  byte matrix[NUM_COLS][NUM_ROWS];   // internal mapping of the LED Matrix
};

#endif
