#include <stdio.h>
#include <limits.h>

#define SIZE 5

struct Stats {
    int min;
    int max;
    double avg;
};

void printArray(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d", *(arr + i));
    }
    printf("\n");
}

int findLargest(int *arr, int size) {
    int max = INT_MIN;
    for (int i = 0; i < size; i++) {
        if (*(arr + i) > max) {
            max = *(arr + i);
        }
    }
    return max;
}

int findSmallest(int *arr, int size) {
    int smallest = INT_MAX;
    for (int i = 0; i < size; i++) {
        if (*(arr + i) < smallest) {
            smallest = *(arr + i);
        }
    }
    return smallest;
}

int sumArray(int *arr, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum = sum + *(arr + i);
    }
    return sum;
}

void bubbleSort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) { // one outer loop = largest number is at the last index
        for (int j = 0; j < size - i - 1; j++) { // minus i removes the useless swaps at the END of the index
            if (*(arr + j) > *(arr + j + 1)) {
                int temp = *(arr + j);
                *(arr + j) = *(arr + j + 1);
                *(arr + j + 1) = temp;
            }
        }
    }
}

struct Stats computeStats(int *arr, int size) {
    int largest = findLargest(arr, size);
    int smallest = findSmallest(arr, size);
    int sum = sumArray(arr, size);
    double avg = sum / (double)size;
    bubbleSort(arr, size);

    struct Stats structToReturn;
    structToReturn.min = smallest;
    structToReturn.max = largest;
    structToReturn.avg = avg;

    return structToReturn;
}

int main(void) {
    int numArray[SIZE] = {5, 4, 3, 2, 1};
    printArray(numArray, SIZE);

    struct Stats stats = computeStats(numArray, SIZE);
    printArray(numArray, SIZE);
    printf("smallest: %d\nlargest: %d\naverage: %.2f\n", stats.min, stats.max, stats.avg);

    return 0;
}