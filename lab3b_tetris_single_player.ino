#include <Arduino.h>
#include "LedMatrix.h"
#include "Joystick.h"
#include "Tetris.h"
#include "BootSequence.h"

const byte JOYSTICK_X_PIN = A4;   // VRX: left / right
const byte JOYSTICK_Y_PIN = A5;   // VRY: up / down

const unsigned long RESTART_LOCKOUT_MS = 1000;   // after game over, don't restart immediatelly


enum Mode { BOOT, GAME }; // 2 modes either the boot/calibrate sequence or the actual game

LedMatrix matrix; // our instantiated led matrix
Joystick joystick(JOYSTICK_X_PIN, JOYSTICK_Y_PIN); // our joystick object
Tetris tetris; // our tetris object
BootSequence bootSequence; // our boot sequence object

Mode mode = BOOT; // start off in boot mode
bool randomSeeded = false;  // weird thing about ardiuno UNO, random isn't random its based off a seed
                           //  so we need to randomize seed once off boot up, for it to be truly random

// starts a new game of Tetris
void startGame() {
  mode = GAME;
  tetris.newGame();
}

void seedRandomOnce() { // we randomly seed the order of randomness off each power cycle, because random isnt random
  if (!randomSeeded) {
    randomSeed(micros());
    randomSeeded = true;
  }
}


void applyJoystickAction(Direction action) { // move joystick
  switch (action) {
    case LEFT:  tetris.moveLeft();  break;
    case RIGHT: tetris.moveRight(); break;
    case UP:    tetris.rotate();    break;
    case DOWN:  tetris.softDrop();  break;
    default:    break;
  }
}

void handleJoystickAction(JoyStickInput actions) { // actually carries out the joystick action
  if (actions.horizontal == NONE && actions.vertical == NONE) { // if no action do nothing
    return;
  }
  seedRandomOnce();
  if (tetris.isOver()) { // if game over wait to start new game
    if (tetris.msSinceGameOver() >= RESTART_LOCKOUT_MS) {
      startGame();
    }
    return;
  }
  applyJoystickAction(actions.horizontal); // otherwise apply horizontal action
  applyJoystickAction(actions.vertical); // apply vertical action
}

void readJoystickInput() { // read the joystick input every cycle
  JoyStickInput actions = joystick.read();
  if (mode == GAME) { // if we playing the game handle it, otherwise if in bootup do nothing
    handleJoystickAction(actions);
  }
}

void updateMode() {
  switch (mode) { // update the mode within
    case BOOT: // if boot sequence see if finished then start game
      if (bootSequence.isFinished()) {
        startGame();
      }
      break;
    case GAME: // otherwise do an update within the tetris game
      tetris.update();
      break;
  }
}

void drawMode() { // draw for either mode
  if (mode == BOOT) {
    bootSequence.draw(matrix);
  } else {
    tetris.draw(matrix);
  }
  matrix.refresh(); // turn the leds on again
}


void setup() {
  matrix.start(); // initialize our matrix
  joystick.calibrate(); // callibrate our joystick during bootup
}

void loop() { // in every loop
  readJoystickInput(); // read the joystick input
  updateMode(); // update the game
  drawMode(); // draw it on each led
}