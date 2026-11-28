/*
Header file for our Tetris game
*/
#ifndef TETRIS_H
#define TETRIS_H

#include <Arduino.h>
#include "LedMatrix.h"

class Tetris {
 public:
  void newGame(); // this function resets the game state and starts a new game, clearing the well and resetting the score
  void update();  // this function is called every loop to update the game state, including gravity and checking for game over

  void moveLeft(); // can figure this one out
  void moveRight();
  void rotate(); // we rotate the piece clockwise, but exceptions
  void softDrop(); // move piece down one row

  bool isOver() const; // our method to check if the game is over
  unsigned long msSinceGameOver() const; // returns the time in ms since the game ended, only use it once isOver() is true
  byte linesCleared() const; // keeps track of our score which is lines cleared

  void draw(LedMatrix &matrix) const; // drawing the state of the game matrix, including the falling piece and the landed blocks, or the blinking score at game over

 private:
  bool fits(byte type, byte rotation, int x, int y) const; // checks if the piece of a given type and rotation fits in the well at the given x and y coordinates
  void tryShift(int colStep); // attempts to shift the piece left or right by colStep, if it fits
  void stepDown(); // moves the piece down one row, and if it doesn't fit, locks the piece in place and spawns a new one
  void lockPiece(); // locks the current piece into the well and checks for full rows to clear
  void removeRow(byte rowToRemove); // removes a full row from the well and shifts all rows above it down by one
  byte clearFullRows(); // checks for full rows in the well, removes them, and returns the number of rows cleared
  void spawnPiece(); // spawns a new piece at the top of the well, and if it doesn't fit, sets the game over state
  void endGame(); // sets the game over state and records the time of game over
  void printScore(LedMatrix &matrix) const; // prints the current score to LED Matrix
  void drawField(LedMatrix &matrix) const; // draw the settled blocks in the field onto the LED matrix
  void drawPiece(LedMatrix &matrix) const; // draw the falling piece onto the LED matrix

  byte field[NUM_ROWS]; // represents the landed blocks, each byte is a row, where each bit is the column state
  byte pieceType; // falling pieces type
  byte pieceRotation; // this picks 4 clockwise rotations of the current piece type
  int pieceX; // falling pieces current column specifically the top left corner (can be negative due to rotation)
  int pieceY; // falling piece current row top left corner
  bool gameOver; // gameover bool
  unsigned long gameOverMs; // millis() when the game ended
  byte _linesCleared; //score
  unsigned long lastGravityMs; // gravity timer
};

#endif
