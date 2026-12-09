#include "raylib.h"
#include "soduku.h"

#define GRID_SIZE 9
#define CELL_SIZE 60
#define BOARD_PX (GRID_SIZE * CELL_SIZE)
#define OFFSET_X 30
#define OFFSET_Y 30

int main(void) {
    const int screenWidth = BOARD_PX + (OFFSET_X * 2);
    const int screenHeight = BOARD_PX + (OFFSET_Y * 2) + 40; // Extra room for status text

    InitWindow(screenWidth, screenHeight, "Raylib Sudoku");
    SetTargetFPS(60);

    int board[GRID_SIZE][GRID_SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    bool isFixed[GRID_SIZE][GRID_SIZE] = {false};
    for (int r = 0; r < GRID_SIZE; r++) {
        for (int c = 0; c < GRID_SIZE; c++) {
            if (board[r][c] != 0) isFixed[r][c] = true;
        }
    }

    int selectedRow = -1;
    int selectedCol = -1;
    const char *statusMsg = "Click a cell and press 1-9 to play (Backspace to clear)";
    Color statusColor = DARKGRAY;

    while (!WindowShouldClose()) {
        // --- 1. INPUT HANDLING ---
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse = GetMousePosition();
            int col = (mouse.x - OFFSET_X) / CELL_SIZE;
            int row = (mouse.y - OFFSET_Y) / CELL_SIZE;

            if (row >= 0 && row < GRID_SIZE && col >= 0 && col < GRID_SIZE) {
                selectedRow = row;
                selectedCol = col;
            } else {
                selectedRow = -1;
                selectedCol = -1;
            }
        }

        if (selectedRow != -1 && selectedCol != -1 && !isFixed[selectedRow][selectedCol]) {
            int key = GetKeyPressed();
            if (key >= KEY_ONE && key <= KEY_NINE) {
                int num = key - KEY_ZERO;
                int prevVal = board[selectedRow][selectedCol];

                // Clear cell temporarily so isValidMove doesn't compare against itself
                board[selectedRow][selectedCol] = 0;
                if (isValidMove(board, selectedRow, selectedCol, num)) {
                    board[selectedRow][selectedCol] = num;
                    statusMsg = "Valid move!";
                    statusColor = DARKGREEN;
                } else {
                    board[selectedRow][selectedCol] = prevVal;
                    statusMsg = "Invalid move! Duplicate in row, column, or 3x3 box.";
                    statusColor = RED;
                }
            } else if (key == KEY_BACKSPACE || key == KEY_DELETE || key == KEY_ZERO) {
                board[selectedRow][selectedCol] = 0;
                statusMsg = "Cell cleared.";
                statusColor = DARKGRAY;
            }
        }

        // --- 2. RENDERING ---
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (selectedRow != -1 && selectedCol != -1) {
            Color highlight = (Color){ 225, 238, 255, 255 };
            DrawRectangle(OFFSET_X, OFFSET_Y + selectedRow * CELL_SIZE, BOARD_PX, CELL_SIZE, highlight);
            DrawRectangle(OFFSET_X + selectedCol * CELL_SIZE, OFFSET_Y, CELL_SIZE, BOARD_PX, highlight);
            DrawRectangle(OFFSET_X + selectedCol * CELL_SIZE, OFFSET_Y + selectedRow * CELL_SIZE, CELL_SIZE, CELL_SIZE, (Color){ 180, 215, 255, 255 });
        }

        int fontSize = 32;
        for (int r = 0; r < GRID_SIZE; r++) {
            for (int c = 0; c < GRID_SIZE; c++) {
                int val = board[r][c];
                if (val != 0) {
                    const char *text = TextFormat("%d", val);
                    int textWidth = MeasureText(text, fontSize);
                    int posX = OFFSET_X + (c * CELL_SIZE) + (CELL_SIZE - textWidth) / 2;
                    int posY = OFFSET_Y + (r * CELL_SIZE) + (CELL_SIZE - fontSize) / 2;

                    Color numColor = isFixed[r][c] ? BLACK : BLUE;
                    DrawText(text, posX, posY, fontSize, numColor);
                }
            }
        }

        for (int i = 0; i <= GRID_SIZE; i++) {
            float thickness = (i % 3 == 0) ? 3.0f : 1.0f;
            Color lineColor = (i % 3 == 0) ? BLACK : LIGHTGRAY;

            Vector2 vStart = { OFFSET_X + i * CELL_SIZE, OFFSET_Y };
            Vector2 vEnd   = { OFFSET_X + i * CELL_SIZE, OFFSET_Y + BOARD_PX };
            DrawLineEx(vStart, vEnd, thickness, lineColor);

            Vector2 hStart = { OFFSET_X, OFFSET_Y + i * CELL_SIZE };
            Vector2 hEnd   = { OFFSET_X + BOARD_PX, OFFSET_Y + i * CELL_SIZE };
            DrawLineEx(hStart, hEnd, thickness, lineColor);
        }

        DrawText(statusMsg, OFFSET_X, OFFSET_Y + BOARD_PX + 12, 18, statusColor);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}