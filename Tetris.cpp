#include "Tetris.h"

const unsigned long GRAVITY_DROP_RATE_MS = 800;  // piece falls one row this often
const unsigned long GAME_OVER_BLINK_MS = 400;  // board toggles on/off this often at game over

const byte EMPTY_ROW = 0x00; // constant to show a field row of empty blocks
const byte FULL_ROW = 0xFF; // constant to show a field row of full blocks

// we make each piece a 4x4 box, so we can easily rotate it and check if it fits in the field
const byte PIECE_BOX_SIZE = 4;
const uint16_t TOP_LEFT_CELL_BIT = 0x8000; // mask bit for the top-left cell of a 4x4
const uint16_t TOP_BOX_ROW_BITS = 0xF000; // mask bits for the top row of a 4x4

const byte NUM_PIECE_TYPES = 7; // the 7 tetrominoes
const byte NUM_ROTATIONS = 4; // the number of clockwise rotations for each piece

// This is our pieces map, so pieces[i][0] is the bit representation of that piece, every other value is the bit value
// of a clockwise rotation from the previous [i][i-1] state
const uint16_t PIECES[NUM_PIECE_TYPES][NUM_ROTATIONS] = {
  {0x0F00, 0x2222, 0x00F0, 0x4444},   // I
  {0x6600, 0x6600, 0x6600, 0x6600},   // O
  {0x4E00, 0x4640, 0x0E40, 0x4C40},   // T
  {0x6C00, 0x4620, 0x06C0, 0x8C40},   // S
  {0xC600, 0x2640, 0x0C60, 0x4C80},   // Z
  {0x8E00, 0x6440, 0x0E20, 0x44C0},   // J
  {0x2E00, 0x4460, 0x0E80, 0xC440},   // L
};

const byte DIGIT_WIDTH = 3; // each digit is 3 columns wide
const byte DIGIT_HEIGHT = 5; // and 5 rows tall
const byte TENS_LEFT_COL = 1; // tens digit uses columns 1-3
const byte ONES_LEFT_COL = 5; // ones digit uses columns 5-7 
const byte SCORE_TOP_ROW = 1; // both digits use rows 1-5
const byte MAX_SCORE = 99;  // two digits can't show more than this

const byte DIGITS[10][DIGIT_HEIGHT] = { // led representation of the numbers
  {0b111, 0b101, 0b101, 0b101, 0b111},   // 0
  {0b010, 0b110, 0b010, 0b010, 0b111},   // 1
  {0b111, 0b001, 0b111, 0b100, 0b111},   // 2
  {0b111, 0b001, 0b111, 0b001, 0b111},   // 3
  {0b101, 0b101, 0b111, 0b001, 0b001},   // 4
  {0b111, 0b100, 0b111, 0b001, 0b111},   // 5
  {0b111, 0b100, 0b111, 0b101, 0b111},   // 6
  {0b111, 0b001, 0b001, 0b001, 0b001},   // 7
  {0b111, 0b101, 0b111, 0b101, 0b111},   // 8
  {0b111, 0b101, 0b111, 0b001, 0b111},   // 9
};

const int SPAWN_X = 2;  // every box spawns at column 2 so it spans from 2-5

// kick is just when you rotate, often times you rotate out of bounds, so you try to move the piece back so the rotation is valid
const int ROTATION_KICKS[] = {0, -1, 1, -2, 2}; // so instead of moving left then rotate; it does it for you
const byte NUM_KICKS = sizeof(ROTATION_KICKS) / sizeof(ROTATION_KICKS[0]);


static bool pieceCellFilled(uint16_t mask, byte boxRow, byte boxCol) { // see if a piece cell is filled
  return mask & (TOP_LEFT_CELL_BIT >> (boxRow * PIECE_BOX_SIZE + boxCol)); // given current row+col we find if that cell is filled
}


static int emptyTopRows(uint16_t mask) { // counts how many empty rows on top
  int rows = 0;
  while (rows < PIECE_BOX_SIZE && (mask & TOP_BOX_ROW_BITS) == 0) {
    mask <<= PIECE_BOX_SIZE;   // shift the next box row up into the top row
    rows++;
  }
  return rows;
}

void Tetris::newGame() { // generate a new game and mark ever row empty and restart game states
  for (byte row = 0; row < NUM_ROWS; row++) {
    field[row] = EMPTY_ROW;
  }
  _linesCleared = 0;
  gameOver = false;
  spawnPiece();
}

void Tetris::spawnPiece() { // spawn a new random piece and if it doesnt fit game over
  pieceType = random(NUM_PIECE_TYPES);
  pieceRotation = 0;
  pieceX = SPAWN_X;
  pieceY = -emptyTopRows(PIECES[pieceType][pieceRotation]);
  lastGravityMs = millis();   // give the new piece a full interval before it falls
  if (!fits(pieceType, pieceRotation, pieceX, pieceY)) {
    endGame();
  }
}

void Tetris::endGame() { // stops game and mark it over
  gameOver = true;
  gameOverMs = millis();
}

bool Tetris::isOver() const { // returns state of game
  return gameOver;
}

unsigned long Tetris::msSinceGameOver() const { // return milliseconds after game is over
  return millis() - gameOverMs;
}

byte Tetris::linesCleared() const { // returns the score
  return _linesCleared;
}

static void drawDigit(LedMatrix &matrix, byte digit, byte leftCol) { // lights one 3x5 digit with its top-left corner
  for (byte row = 0; row < DIGIT_HEIGHT; row++) {
    for (byte col = 0; col < DIGIT_WIDTH; col++) {
      if ((DIGITS[digit][row] >> (DIGIT_WIDTH - 1 - col)) & 1) { // leftmost bit = column 0 of the digit
        matrix.setLed(leftCol + col, SCORE_TOP_ROW + row, true);
      }
    }
  }
}

void Tetris::printScore(LedMatrix &matrix) const { // we print out the score on the LED display using a 2 3x5 boxes that have a maximum score of 99
  matrix.clear(); // the board is hidden at game over, only the score shows
  bool blinkedOff = ((millis() - gameOverMs) / GAME_OVER_BLINK_MS) % 2 == 1; // starts lit, then off/on every GAME_OVER_BLINK_MS
  if (blinkedOff) {
    return;
  }
  byte score = min(_linesCleared, MAX_SCORE);
  drawDigit(matrix, score / 10, TENS_LEFT_COL);
  drawDigit(matrix, score % 10, ONES_LEFT_COL);
}

void Tetris::moveLeft() { // tries to move left
  if (!gameOver) {
    tryShift(-1);
  }
}

void Tetris::moveRight() { // tries to move right
  if (!gameOver) {
    tryShift(1);
  }
}


void Tetris::rotate() { // rotate the piece with kicks
  if (gameOver) {
    return;
  }
  byte newRotation = (pieceRotation + 1) % NUM_ROTATIONS; // pick which clockwise rotation we doing
  for (byte kick = 0; kick < NUM_KICKS; kick++) { // see if the rotated piece fits perfectly/go through each kick rotation to see if we have a valid rotation
    int newX = pieceX + ROTATION_KICKS[kick]; 
    if (fits(pieceType, newRotation, newX, pieceY)) { // if it does fit we rotate to this position and piece cell updates
      pieceRotation = newRotation;
      pieceX = newX;
      return;
    }
  }
}

void Tetris::softDrop() { // move the piece down
  if (!gameOver) {
    stepDown();
  }
}

void Tetris::update() { // drop the piece every GRAVITY_DROP_RATE ms
  if (gameOver) {
    return;
  }
  if (millis() - lastGravityMs >= GRAVITY_DROP_RATE_MS) {
    lastGravityMs = millis();
    stepDown();
  }
}

bool Tetris::fits(byte type, byte rotation, int x, int y) const { // hard function that actually checks if the piece fits
  uint16_t mask = PIECES[type][rotation]; // we get the piece and its current oreintation
  for (byte boxRow = 0; boxRow < PIECE_BOX_SIZE; boxRow++) { // for each cell in the 4x4
    for (byte boxCol = 0; boxCol < PIECE_BOX_SIZE; boxCol++) {
      if (!pieceCellFilled(mask, boxRow, boxCol)) { // see if that cell is filled or not
        continue;
      }
      int row = y + boxRow; // convert to actual position of the LED
      int col = x + boxCol;
      if (col < 0 || col >= NUM_COLS || row < 0 || row >= NUM_ROWS) {
        return false;   // if outside the playable region we return false
      }
      if ((field[row] >> col) & 1) {
        return false;   // overlaps a settled block
      }
    }
  }
  return true;
}

void Tetris::tryShift(int colStep) { // see if we can shift the falling block either left or right or the column
  if (fits(pieceType, pieceRotation, pieceX + colStep, pieceY)) {
    pieceX += colStep;
  }
}

void Tetris::stepDown() { // we move the piece down
  if (fits(pieceType, pieceRotation, pieceX, pieceY + 1)) { // if it fits then we move the top-left corner of box down
    pieceY++;
    return;
  }
  lockPiece(); // if it lands then we lock the piece
  byte rowsRemoved = clearFullRows(); // remove the rows
  _linesCleared += rowsRemoved; // appends rows removed

  spawnPiece(); // spanw new piece
}

void Tetris::lockPiece() {
  uint16_t mask = PIECES[pieceType][pieceRotation]; // take the current piece and its rotation
  for (byte boxRow = 0; boxRow < PIECE_BOX_SIZE; boxRow++) {
    for (byte boxCol = 0; boxCol < PIECE_BOX_SIZE; boxCol++) {
      if (pieceCellFilled(mask, boxRow, boxCol)) { // fill the cell
        field[pieceY + boxRow] |= (1 << (pieceX + boxCol));
      }
    }
  }
}

void Tetris::removeRow(byte rowToRemove) { // we remove the x amont of rows
  for (byte row = rowToRemove; row > 0; row--) { // for each row we set it as the previous
    field[row] = field[row - 1];
  }
  field[0] = EMPTY_ROW; // we make a new row at the top
}

byte Tetris::clearFullRows() { // we clear all rows that are now filled
  byte rowsRemoved = 0;
  int row = NUM_ROWS - 1;   // scan bottom to top
  while (row >= 0) {
    if (field[row] == FULL_ROW) { // if it is full
      removeRow(row);   // the row above drops into this one, so check this row again
      rowsRemoved++; // increment total removed rows
    } else {
      row--;
    }
  }
  return rowsRemoved; //return the total
}

void Tetris::draw(LedMatrix &matrix) const { // we draw the current game state and the fallen piece as its falling
  if (gameOver) { // at game over show the blinking score instead of the board
    printScore(matrix);
    return;
  }
  drawField(matrix);
  drawPiece(matrix);
}

void Tetris::drawField(LedMatrix &matrix) const { // we just draw the whole board one row at a time
  for (byte row = 0; row < NUM_ROWS; row++) {
    matrix.setRow(row, field[row]); // set each row
  }
}

void Tetris::drawPiece(LedMatrix &matrix) const { // draws the falling piece
  uint16_t mask = PIECES[pieceType][pieceRotation]; // get the current piece and rotation
  for (byte boxRow = 0; boxRow < PIECE_BOX_SIZE; boxRow++) {
    for (byte boxCol = 0; boxCol < PIECE_BOX_SIZE; boxCol++) {
      if (pieceCellFilled(mask, boxRow, boxCol)) { // if the cell is filled
        matrix.setLed(pieceX + boxCol, pieceY + boxRow, true); // we set the led to turn on
      }
    }
  }
}