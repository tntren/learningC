#include <stdio.h>

void swapPointers(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main(void) {
    int x = 5;
    int y = 11;

    printf("x: %d\ny: %d\n", x, y);
    swapPointers(&x, &y);
    printf("x: %d\ny: %d\n", x, y);
    return 0;
}