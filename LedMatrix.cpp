#include "LedMatrix.h"

// initialize our pin mappings
const byte ANODE_PINS[NUM_ROWS]   = {13, 12, 11, 10, 9, 8, 7, 6};  
const byte CATHODE_PINS[NUM_COLS] = {A3, A2, A1, A0, 5, 4, 3, 2};  

const unsigned int ROW_TIME_ON = 500;   // each row is lit this long per refresh (~240 Hz total)

// we initializes the pin modes and turns all LEDs off.
void LedMatrix::start() {
  for (byte row = 0; row < NUM_ROWS; row++) {
    pinMode(ANODE_PINS[row], OUTPUT);
    digitalWrite(ANODE_PINS[row], HIGH); // we turn the row off
  }
  for (byte col = 0; col < NUM_COLS; col++) {
    pinMode(CATHODE_PINS[col], OUTPUT);
    digitalWrite(CATHODE_PINS[col], HIGH); // we turn the column off
  }
  clear(); // we map each led to off
}

// Turns every LED in the matrix off
void LedMatrix::clear() {
  for (byte col = 0; col < NUM_COLS; col++) {
    for (byte row = 0; row < NUM_ROWS; row++) {
      matrix[col][row] = 0;
    }
  }
}

// turn on or off one LED in matrix
void LedMatrix::setLed(byte col, byte row, bool isOn) {
  matrix[col][row] = isOn ? 1 : 0;
}

// Sets a whole row of the matrix from a bitmask: bit c set = column c lit
void LedMatrix::setRow(byte row, byte columnCode) {
  for (byte col = 0; col < NUM_COLS; col++) {
    setLed(col, row, (columnCode >> col) & 1); // we go from LSB to MSB, column 0 is bit 0, but in the array it's still left to right
  }
}

// we refresh the display by turning every led on/off using the matrix mapping, cant light a 64 pattern at once so refresh
void LedMatrix::refresh() {
  for (byte row = 0; row < NUM_ROWS; row++) {
    // we multiplex the rows: turn one row on at a time, and pre set the cathods of that row to the correct on/off state
    for (byte col = 0; col < NUM_COLS; col++) {
      digitalWrite(CATHODE_PINS[col], matrix[col][row] ? LOW : HIGH);
    }
    digitalWrite(ANODE_PINS[row], LOW);    // row on
    delayMicroseconds(ROW_TIME_ON);
    digitalWrite(ANODE_PINS[row], HIGH);   // row off
  }
}
