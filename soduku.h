#ifndef SODUKU_H
#define SODUKU_H

int checkRow(int matrix[9][9], int row, int col, int value);
int checkColumn(int matrix[9][9], int row, int col, int value);
int checkGrid(int matrix[9][9], int row, int col, int value);
int isValidMove(int matrix[9][9], int row, int col, int value);
int validateBoard(int matrix[9][9]);

#endif // SODUKU_H