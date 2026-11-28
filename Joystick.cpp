#include "Joystick.h"

const bool X_INVERTED = false; // if we solder incorrectly we can invert axis to get proper readings
const bool Y_INVERTED = false; // invert y

const int DEAD_ZONE_THRESHOLD = 140;  // threshold to determine if joystick pushed
const int ROTATE_THRESHOLD = 180; // this value is different specfically for up, because rotation is a single event, so more buffer for the rotation
const int ROTATE_HELD_THRESHOLD = 120; // after we gurantee a rotation, the stick has to drop back below this before we can rotate again

/*
Note phrasing of delay but we are not delaying the code execution/pausing the processor
We are delaying when we do the next action, still reading the input in real time.
So not the actual delays that are warned in lab
*/
const unsigned long HORIZONTAL_DELAY_MS = 250; // delay to wait before we pick our first horizontal action
const unsigned long REPEAT_RATE_MS = 120; // new delay if user is holding the direction, to repeat action
const unsigned long SOFT_DROP_MS = 80; // this is delay for dropping down, when user holding down, want to make it faster than moving left or right


const long DIAGONAL_PERCENT = 40; // we have a ratio of the difference between the 2 axis, if smaller at least this percent of the larger consider it a diagonal


Joystick::Joystick(byte xPin, byte yPin) // initializes the joystick object with the analog pins for X and Y
    : xPin(xPin), yPin(yPin), _centerX(0), _centerY(0),
      horizontalActions{NONE, 0, 0}, verticalActions{NONE, 0, 0}, _rotateArmed(true) {}


void Joystick::calibrate() { // calibrates the joystick
  long sumX = 0;   // basically tracking a running sum
  long sumY = 0;
  for (byte sample = 0; sample < 10; sample++) { // adding the sums
    sumX += analogRead(xPin);
    sumY += analogRead(yPin);
  }
  _centerX = sumX / 10; // then dividing by 10 to get the average reading for each axis
  _centerY = sumY / 10; // thus this is our calibrated resting pos for the joystick
}

int Joystick::centerX() const { // resting pos of x
  return _centerX;
}

int Joystick::centerY() const { // resting pos of Y
  return _centerY;
}


int Joystick::rightOffset() const { // see how far right we pushed
  int offset = analogRead(xPin) - _centerX; // subtract read by the resting pos to see how far we pushed
  return X_INVERTED ? -offset : offset; // if offset negative, we push left. otherwise right, if inverted swap the sign
}

int Joystick::upOffset() const { //. same thing above but for up/down direction
  int offset = _centerY - analogRead(yPin);
  return Y_INVERTED ? -offset : offset;
}

Direction Joystick::strongestDirection(int offsetRight, int offsetUp) const { // returns the direction we are pushing
  if (abs(offsetRight) <= DEAD_ZONE_THRESHOLD && abs(offsetUp) <= DEAD_ZONE_THRESHOLD) { // check if both axis cross threshold
    return NONE; // if not we do nothing
  }
  if (abs(offsetRight) >= abs(offsetUp)) { // see if offset right bigger than Up
    return (offsetRight > 0) ? RIGHT : LEFT; // our main direction becomes the horizontal direction
  }
  return (offsetUp > 0) ? UP : DOWN; // otherwise vertical direction
}

bool Joystick::isDownDiagonal(int offsetRight, int offsetUp) const { // we can process multiple inputs
  long across = abs(offsetRight); // how far pushed sideways in any direction
  long down = -offsetUp; // how far pushed down, we only care about down, not up
  if (across <= DEAD_ZONE_THRESHOLD || down <= DEAD_ZONE_THRESHOLD) { // if either axis is below threshold, we don't consider it a diagonal
    return false;
  }
  // decides if diagonal is down or 2 commands
  return min(across, down) * 100 >= max(across, down) * DIAGONAL_PERCENT;
}

JoyStickInput Joystick::heldDirections(int offsetRight, int offsetUp) const {
  JoyStickInput held = {NONE, NONE}; // we initialize our held direction to none, held.horizontal and held.vertical
  if (isDownDiagonal(offsetRight, offsetUp)) { // if we are going diagnoal
    held.horizontal = (offsetRight > 0) ? RIGHT : LEFT; // set otherwise
    held.vertical = DOWN;
    return held; // return our held direction
  }
  Direction direction = strongestDirection(offsetRight, offsetUp); // if not diagnoal pick a direction
  if (direction == LEFT || direction == RIGHT) {
    held.horizontal = direction;
  } else {
    held.vertical = direction;
  }
  return held; // return our direction
}

Direction Joystick::rotateEvent(Direction vertical, int offsetUp) { // we rotate only once per push, it fires when we meet ROTATE_THRESHOLD and re-arms only after it drops back below ROTATE_HELD_THRESHOLD, so jitter near the threshold can't fire extra rotates.
  if (_rotateArmed && vertical == UP && offsetUp > ROTATE_THRESHOLD) { // if we are armed and we tryna rotate and we meet threshold
    _rotateArmed = false; // reset the state
    return UP; // return rotate action
  }
  if (!_rotateArmed && offsetUp < ROTATE_HELD_THRESHOLD) { // this when we are not armed and we are below the threshold, so we can re-arm for the next push
    _rotateArmed = true;
  }
  return NONE; // otherwise we do nothing
}

Direction Joystick::repeatActions(ActionManager &timer, Direction direction,
                                  unsigned long firstWaitMs, unsigned long repeatWaitMs) { // this is for held actions and so we return the previous and if held continue returning it
  unsigned long now = millis();
  bool newPush = (direction != timer.held); // if we are pushing a new direction, we reset the timer and return the new direction
  timer.held = direction;
  if (direction == NONE) {
    return NONE;
  }
  if (newPush) { // if we are pushing a new direction, we reset the timer and return the new direction
    timer.lastEventMs = now;
    timer.waitMs = firstWaitMs;
    return direction;
  }
  if (now - timer.lastEventMs >= timer.waitMs) { // if we are holding the same direction, we check if we have waited long enough to fire the next action
    timer.lastEventMs = now;
    timer.waitMs = repeatWaitMs;
    return direction;
  }
  return NONE; // otherwise we do nothing
}

JoyStickInput Joystick::read() { // this loop's events; call every loop so the actions stay current
  int offsetRight = rightOffset(); // get our offsets for each axis
  int offsetUp = upOffset();
  JoyStickInput held = heldDirections(offsetRight, offsetUp); // get our held directions, if we are pushing down and right at the same time, we will return both directions
  Direction heldDown = (held.vertical == DOWN) ? DOWN : NONE; // we only want to repeat the down action, not the up action, so if we are holding down, we will return down, otherwise none

  JoyStickInput actions = {NONE, NONE}; // initialize our actions to none
  actions.horizontal = repeatActions(horizontalActions, held.horizontal, HORIZONTAL_DELAY_MS, REPEAT_RATE_MS); // we repeat the horizontal actions, if we are holding left or right, we will return the direction, otherwise none
  Direction drop = repeatActions(verticalActions, heldDown, SOFT_DROP_MS, SOFT_DROP_MS); // we repeat the down action, if we are holding down, we will return down, otherwise none
  Direction rotate = rotateEvent(held.vertical, offsetUp); // we check if we are rotating, if we are pushing up and meet the threshold, we will return up, otherwise none
  actions.vertical = (rotate != NONE) ? rotate : drop; // if we are rotating, we will return up, otherwise we will return down if we are holding down, otherwise none
  return actions; // return our actions
}