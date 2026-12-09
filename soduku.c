
#include "soduku.h"

// Check whether a number already exists in the row
int checkRow(int matrix[9][9], int row, int col, int value)
{
    for (int j = 0; j < 9; j++)
    {
        if (j == col)
            continue;

        if (matrix[row][j] == value)
            return 0;
    }

    return 1;
}

// Check whether a number already exists in the column
int checkColumn(int matrix[9][9], int row, int col, int value)
{
    for (int i = 0; i < 9; i++)
    {
        if (i == row)
            continue;

        if (matrix[i][col] == value)
            return 0;
    }

    return 1;
}

// Check whether a number already exists in the 3x3 grid
int checkGrid(int matrix[9][9], int row, int col, int value)
{
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = startRow; i < startRow + 3; i++)
    {
        for (int j = startCol; j < startCol + 3; j++)
        {
            if (i == row && j == col)
                continue;

            if (matrix[i][j] == value)
                return 0;
        }
    }

    return 1;
}

// Check whether a number can be placed in a particular cell
int isValidMove(int matrix[9][9], int row, int col, int value)
{
    if (checkRow(matrix, row, col, value) &&
        checkColumn(matrix, row, col, value) &&
        checkGrid(matrix, row, col, value))
    {
        return 1;
    }

    return 0;
}

// Check whether the entire board contains duplicate numbers
int validateBoard(int matrix[9][9])
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            int current = matrix[i][j];

            if (current == 0)
                continue;

            // Temporarily clear the current cell
            matrix[i][j] = 0;

            int valid = isValidMove(matrix, i, j, current);

            // Restore the original number
            matrix[i][j] = current;

            if (!valid)
                return 0;
        }
    }

    return 1;
}


