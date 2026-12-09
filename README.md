# Raylib Sudoku (C + raylib)

A 9x9 Sudoku game written in C using [raylib](https://www.raylib.com/) for graphics and input, with game rule validation separated into its own module.

## Project Files

* `ui.c` — Raylib window, grid rendering, mouse/keyboard input, and main loop
* `soduku.c` — Sudoku rule validation (`checkRow`, `checkColumn`, `checkGrid`, `isValidMove`, `validateBoard`)
* `soduku.h` — Header file declaring the Sudoku functions shared with `ui.c`
* `README.md` — Project overview, controls, compilation guide, and GitHub release instructions

## Controls

* **Left Click:** Select a cell on the 9x9 board (black numbers are starting clues; blue numbers are player entries).
* **Keys `1`–`9`:** Enter a number in a selected non-clue cell. Moves are validated against row, column, and 3x3 box rules.
* **Backspace / Delete / `0`:** Clear a number you placed in a selected non-clue cell.

## Compiling From Source (Windows / MinGW / w64devkit)

If you want to compile the source files yourself, compile `ui.c` and `soduku.c` together and link `raylib` along with Windows system libraries:

```bash
gcc ui.c soduku.c -o sudoku.exe -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm


