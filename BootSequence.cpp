#include "BootSequence.h"

const unsigned long RING_ON_MS = 300; // how long a ring stays on
const byte NUM_RINGS = NUM_ROWS / 2;  // number of rings
const unsigned long RINGS_MS = NUM_RINGS * RING_ON_MS; // how long the whole ring sequence lasts
const unsigned long SMILEY_MS = 1500;     // how long the smiley face is on

// byte array representation of our simely face, note backwards: doesnt matter coz symmetrically
const byte SMILEY[NUM_ROWS] = {
  0b00111100,   // ..####..
  0b01000010,   // .#....#.
  0b10100101,   // #.#..#.# 
  0b10000001,   // #......#
  0b10100101,   // #.#..#.# 
  0b10011001,   // #..##..#  
  0b01000010,   // .#....#.
  0b00111100,   // ..####..
};

// this function returns which ring number a given col,row is in, and then we use that to light up each ring in drawRing
static byte ringOf(byte col, byte row) {
  byte leftOrRight = min(col, NUM_COLS - 1 - col); // we see how far the col is from the left/right edge and pick the min to be its ring wave
  byte topOrBottom = min(row, NUM_ROWS - 1 - row);  // same thing above but with cols
  return min(leftOrRight, topOrBottom); // we take the minimum of the two to get it's ring number
}

// light a ring from the outer edge to inner most.
static void drawRing(LedMatrix &matrix, byte ring) {
  for (byte row = 0; row < NUM_ROWS; row++) {
    for (byte col = 0; col < NUM_COLS; col++) {
      matrix.setLed(col, row, ringOf(col, row) == ring); // turn on led if it is its ring, otherwise turn it off
    }
  }
}

// draws the smiley face
static void drawSmiley(LedMatrix &matrix) {
  for (byte row = 0; row < NUM_ROWS; row++) {
    matrix.setRow(row, SMILEY[row]); // set the row and use the binary rep coz easier
  }
}


// returns true if both sequence done
bool BootSequence::isFinished() const {
  return millis() >= RINGS_MS + SMILEY_MS;
}

// draw the current state of our boot matrix
void BootSequence::draw(LedMatrix &matrix) const {
  unsigned long elapsed = millis();
  if (elapsed < RINGS_MS) {
    drawRing(matrix, elapsed / RING_ON_MS); // we divide to get the right ring number to draw
  } else {
    drawSmiley(matrix);
  }
}

