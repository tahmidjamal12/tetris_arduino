/*
Header file for our Joystick instantiation. Figure out joystick directions
*/

#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <Arduino.h>

enum Direction { NONE, LEFT, RIGHT, UP, DOWN }; // have our direction enum states


struct JoyStickInput { // every input we read should be given a direction as to where we think its going
  Direction horizontal;   // LEFT, RIGHT or NONE
  Direction vertical;   // UP, DOWN or NONE
};

class Joystick {
 public:
  Joystick(byte xPin, byte yPin); // we read the analog values from the joystick

  void calibrate(); // figure out our resting position x,y
  JoyStickInput read();       // this loop's events; call every loop so the actions stay current
  int centerX() const;   // resting reading of each axis, from calibrate()
  int centerY() const;

 private:
  struct ActionManager {
    Direction held; // this was the direction of the last action
    unsigned long lastEventMs; // time of last event
    unsigned long waitMs; // how long we wait before firing the next action, this is set to firstWaitMs after a direction change, and repeatWaitMs after each action
  }; // it changes if its held or if its a new direction, and it changes the waitMs accordingly

  int rightOffset() const; // returns how far stick is pushed right
  int upOffset() const; // returns how far stick is pushed up
  Direction strongestDirection(int offsetRight, int offsetUp) const; // returns the most likely input direction the user is trying to give
  bool isDownDiagonal(int offsetRight, int offsetUp) const; // if we push down and right at the saem time
  JoyStickInput heldDirections(int offsetRight, int offsetUp) const; // returns directions currently being held
  Direction rotateEvent(Direction vertical, int offsetUp); // returns UP exactly 1 time per user pushes up.
  static Direction repeatActions(ActionManager &timer, Direction direction,
                                  unsigned long firstWaitMs, unsigned long repeatWaitMs); // this is for held actions and so we return the previous and if held continue returning it

  byte xPin; // X analog pin reading
  byte yPin; // Y analog pin reading
  int _centerX; // calibrated resting position of joystick X
  int _centerY; // and y axis
  ActionManager horizontalActions; // manages horizontal actions
  ActionManager verticalActions; // manages vertical actions
  bool _rotateArmed; // if we are rotating, we don't want to rotate again until the stick is released and re-pushed kinda arming the rotate
};

#endif
