# Tetris on an Arduino 8×8 LED Matrix

Single-player Tetris for an Arduino UNO, played on an 8×8 LED matrix with an analog joystick.

## Demo

- [▶ Demo 1](demo/demo_1.mp4)
- [▶ Demo 2](demo/demo_2.mp4)
- [▶ Demo 3](demo/demo_3.mp4)

## Controls

| Joystick | Action          |
|----------|-----------------|
| Left     | Move left       |
| Right    | Move right      |
| Up       | Rotate          |
| Down     | Soft drop       |

On power-up the joystick calibrates and a boot animation plays, then the game starts. Your score is the number of lines cleared, and it blinks on the matrix at game over. Move the joystick to start a new game (after a 1-second lockout).

## Wiring

| Joystick pin | Arduino pin |
|--------------|-------------|
| VRX          | A4          |
| VRY          | A5          |

## Files

- `lab3b_tetris_single_player.ino`: main loop; switches between boot mode and game mode
- `Tetris.cpp/.h`: game logic (pieces, rotation, collisions, line clears, scoring)
- `LedMatrix.cpp/.h`: drives the 8×8 LED matrix
- `Joystick.cpp/.h`: joystick calibration and direction reading
- `BootSequence.cpp/.h`: startup animation
