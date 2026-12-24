#include <stdio.h>
#include <time.h>

#define ROWS 10
#define COLS 20

const char map[ROWS][COLS + 1] = {
    "#####...............",
    "#!..#...............",
    "#..#................",
    "#...#...............",
    "#..#................",
    "#...#...............",
    "#..#................",
    "#...#...............",
    "#..#................",
    "#...................",
};

void updateCells(char arr[ROWS][COLS]) {
    static int calls = 0;

    if (calls > 0) {
        printf("\033[H\033[2J\033[3J"); // black magic thing AI made ill learn later
    }

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            printf("%c", arr[r][c]);
        }
        printf("\n");
    }
    fflush(stdout);
    calls++;
}

void loadMap(char arr[ROWS][COLS], int* x, int* y) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            arr[r][c] = map[r][c];
            if (arr[r][c] == '!') {
                *x = r;
                *y = c;
            }
        }
    }
}

int moveIsOutOfBounds(int x, int y) {
    int outOfBounds = 0;
    if ((x > 9 || x < 0) || (y > 19 || y < 0)) {
        outOfBounds = 1;
    }
    return outOfBounds;
}

int canMove(char grid[ROWS][COLS], char key, int* x, int* y) {
    int move = 0;

    switch (key) {
        case 'w': {
            int dX = *x - 1;
            int dY = *y;
            if (!moveIsOutOfBounds(dX, dY) && grid[dX][dY] != '#') {
                move++;
            }
            break;
        }
        case 'a': {
            int dX = *x;
            int dY = *y - 1;
            if (!moveIsOutOfBounds(dX, dY) && grid[dX][dY] != '#') {
                move++;
            }
            break;
        }
        case 's': {
            int dX = *x + 1;
            int dY = *y;
            if (!moveIsOutOfBounds(dX, dY) && grid[dX][dY] != '#') {
                move++;
            }
            break;
        }
        case 'd': {
            int dX = *x;
            int dY = *y + 1;
            if (!moveIsOutOfBounds(dX, dY) && grid[dX][dY] != '#') {
                move++;
            }
            break;
        }
    }

    return move;
}

void movePlayer(char grid[ROWS][COLS], char key, int* x, int* y) {
    if (canMove(grid, key, x, y)) {
        grid[*x][*y] = '.';
        switch (key) {
            case 'w': {
                int dX = *x - 1;
                int dY = *y;
                grid[dX][dY] = '!';
                *x = dX;
                break;
            }
            case 'a': {
                int dX = *x;
                int dY = *y - 1;
                grid[dX][dY] = '!';
                *y = dY;
                break;
            }
            case 's': {
                int dX = *x + 1;
                int dY = *y;
                grid[dX][dY] = '!';
                *x = dX;
                break;
            }
            case 'd': {
                int dX = *x;
                int dY = *y + 1;
                grid[dX][dY] = '!';
                *y = dY;
                break;
            }
        }
    }
}

int main(void) {
    char grid[ROWS][COLS];
    int x = 0;
    int y = 0;
    loadMap(grid, &x, &y);
    updateCells(grid);

    int key;
    while ((key = getchar())) {
        if (key == '\n') continue;

        switch (key) {
            case 'w': {
                movePlayer(grid, key, &x, &y);
                break;
            }
            case 'a': {
                movePlayer(grid, key, &x, &y);
                break;
            }
            case 's': {
                movePlayer(grid, key, &x, &y);
                break;
            }
            case 'd': {
                movePlayer(grid, key, &x, &y);
                break;
            }
        }
        updateCells(grid);
    }

    return 0;
}