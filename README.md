# Tetris on an Arduino 8×8 LED Matrix

Single-player Tetris for an Arduino UNO, played on an 8×8 LED matrix with an analog joystick.

## Demo



https://github.com/user-attachments/assets/0c0b4358-fae7-4a90-8278-932728c556a3



https://github.com/user-attachments/assets/4fd914f4-4b59-47bc-b9c3-4d8d3a0db429




https://github.com/user-attachments/assets/1a90f2c0-49b0-40e3-a177-632a69de7c5f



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
