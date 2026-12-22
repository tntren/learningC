#include <stdio.h>

void addFive(int *n) {
    *n = *n + 5;
}

int main(void) {
    int x = 0;

    addFive(&x);
    printf("x: %d", x);
}