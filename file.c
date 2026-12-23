#include <stdio.h>

#define ROWS 10
#define COLS 20

void printCells(char arr[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", arr[i][j]);
        }
        printf("\n");
    }
}

void fillCells(char arr[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            arr[i][j] = '.';
        }
    }
}

void countNeighbors(char arr[ROWS][COLS], int row, int col) {

}

int main (void) {
    char grid[ROWS][COLS];
    fillCells(grid);
    printCells(grid);

    grid[1][3] = '#';
    printCells(grid);

    return 0;
}