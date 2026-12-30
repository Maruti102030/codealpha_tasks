#include <cstdlib>
#include <iostream>
#include <string>
using namespace std;

const int N = 9;

// Can num be placed at (row, col) under the row, column and 3x3 box rules?
bool isSafe(int grid[N][N], int row, int col, int num) {
    for (int i = 0; i < N; i++)
        if (grid[row][i] == num || grid[i][col] == num) return false;
    int boxRow = row - row % 3, boxCol = col - col % 3;
    for (int r = boxRow; r < boxRow + 3; r++)
        for (int c = boxCol; c < boxCol + 3; c++)
            if (grid[r][c] == num) return false;
    return true;
}

// Check that the given numbers do not already break the rules
bool isValidPuzzle(int grid[N][N]) {
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++) {
            int num = grid[r][c];
            if (num == 0) continue;
            grid[r][c] = 0;
            bool safe = isSafe(grid, r, c, num);
            grid[r][c] = num;
            if (!safe) return false;
        }
    return true;
}

// Backtracking: fill the next empty cell, undo if it leads to a dead end
bool solve(int grid[N][N]) {
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++) {
            if (grid[r][c] != 0) continue;
            for (int num = 1; num <= N; num++) {
                if (!isSafe(grid, r, c, num)) continue;
                grid[r][c] = num;
                if (solve(grid)) return true;
                grid[r][c] = 0;
            }
            return false;
        }
    return true;  // no empty cell left
}

void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        if (r % 3 == 0) cout << "+-------+-------+-------+\n";
        for (int c = 0; c < N; c++) {
            if (c % 3 == 0) cout << "| ";
            if (grid[r][c] == 0) cout << ". ";
            else cout << grid[r][c] << ' ';
        }
        cout << "|\n";
    }
    cout << "+-------+-------+-------+\n";
}

void readGrid(int grid[N][N]) {
    cout << "Enter 9 rows of 9 digits each (0 or . for empty cells).\n";
    for (int r = 0; r < N; r++) {
        while (true) {
            cout << "Row " << r + 1 << ": ";
            string line;
            if (!getline(cin, line)) {
                cout << "\nInput ended. Exiting.\n";
                exit(1);
            }
            string cells;
            bool ok = true;
            for (char ch : line) {
                if (ch == ' ') continue;
                if (ch == '.') ch = '0';
                if (ch < '0' || ch > '9') ok = false;
                cells += ch;
            }
            if (ok && cells.size() == N) {
                for (int c = 0; c < N; c++) grid[r][c] = cells[c] - '0';
                break;
            }
            cout << "Invalid row. Enter exactly 9 cells.\n";
        }
    }
}

int main() {
    int grid[N][N];
    cout << "===== SUDOKU SOLVER =====\n";
    readGrid(grid);

    cout << "\nPuzzle:\n";
    printGrid(grid);

    if (!isValidPuzzle(grid)) {
        cout << "Invalid puzzle: a number repeats in a row, column or box.\n";
        return 1;
    }
    if (!solve(grid)) {
        cout << "This puzzle has no solution.\n";
        return 1;
    }
    cout << "\nSolution:\n";
    printGrid(grid);
    return 0;
}
