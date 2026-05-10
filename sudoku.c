#include <stdio.h>
#include <stdbool.h>

#define N 9

// Utility function to print the solved grid
void printGrid(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%2d ", grid[row][col]);
        }
        printf("\n");
    }
}

// Function to check if placing 'num' in grid[row][col] violates Sudoku rules
bool isSafe(int grid[N][N], int row, int col, int num) {
    // 1. Check if 'num' is already in the current row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) {
            return false;
        }
    }

    // 2. Check if 'num' is already in the current column
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num) {
            return false;
        }
    }

    // 3. Check if 'num' is already in the current 3x3 subgrid
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }

    return true; // Safe to place
}

// Core backtracking function
bool solveSudoku(int grid[N][N], int row, int col) {
    // Base Case: If we have reached the 9th row and 9th column, the board is solved
    if (row == N - 1 && col == N) {
        return true;
    }

    // If column reaches N, move to the next row and reset column to 0
    if (col == N) {
        row++;
        col = 0;
    }

    // If the current cell is already filled, skip it and move to the next column
    if (grid[row][col] != 0) {
        return solveSudoku(grid, row, col + 1);
    }

    // Try placing numbers 1 to 9 in the empty cell
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            // Make a tentative assignment
            grid[row][col] = num;

            // Recurse to see if this assignment leads to a solution
            if (solveSudoku(grid, row, col + 1)) {
                return true;
            }

            // BACKTRACK: Undo the assignment if it leads to a dead end
            grid[row][col] = 0;
        }
    }

    // Trigger backtracking to the previous empty cell
    return false;
}

int main() {
    // 0 represents unassigned (empty) cells
    int grid[N][N] = {
        {3, 0, 6, 5, 0, 8, 4, 0, 0},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 5, 2, 0, 6, 3, 0, 0}
    };

    if (solveSudoku(grid, 0, 0) == true) {
        printf("Sudoku Solved Successfully:\n");
        printGrid(grid);
    } else {
        printf("No solution exists for the given Sudoku.\n");
    }

    return 0;
}