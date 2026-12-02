/*
Author: Celtic
Date: 11/4/26
Revision: v1.0
Goal: Create a 2D array using the stack, with the first two elements being the column and row.
*/

#include <stdio.h>
#include <stdlib.h> // used for malloc function

#define NUM_OF_ROWS 12
#define NUM_OF_COLUMNS 8

/* Prints an array in a neat format */
void printPointerArray(int* arr, int size) {
    printf("\n{ ");
    for (int i = 0; i <= size - 1; i++) { // Subtracting 1 because size starts counting from 1 not 0.
        printf("[%d] = %d, ", i, arr[i]);
    }
    printf("}");
}

int getMinimum(int* arr, int size) {

    int minimum = INT_MAX; // set to biggest number so the first value in the loop will set the "bar" for how small the next's gotta be.
    for (int i = 0; i < size; i++) {
        if (arr[i] < minimum) {
            minimum = arr[i];
        }
    }
    return minimum;
}

int getMaximum(int* arr, int size) {

    int maximum = INT_MIN; // set to the lowest number so the first value in the loop will set the "bar" for how big the next's gotta be.
    for (int i = 0; i < size; i++) {
        if (arr[i] > maximum) {
            maximum = arr[i];
        }
    }
    return maximum;
}

float getAverage(int* arr, int size) {
    float total = 0.0; // numbers gets added to the "pot", which'll get divided to find the total
    float fSize = (float)size;
    for (int i = 0; i < size; i++) {
        total += (float)arr[i];
    }

    return total/fSize;
}

int main() {

    int *pMinimum;
    int *pMaximum;
    float *pAverage;

    int* rows = malloc(sizeof(int[NUM_OF_ROWS]));
    rows[0] = NUM_OF_ROWS;

    int* columns = malloc(sizeof(int[NUM_OF_COLUMNS]));
    columns[0] = NUM_OF_COLUMNS;

    int twoDArray[NUM_OF_COLUMNS][NUM_OF_ROWS] = malloc( sizeof(int[NUM_OF_COLUMNS]) * sizeof(int[NUM_OF_ROWS]) );

    twoDArray = {
        {12, 838, 212, 89, 367, 394, 628, 562, 422, 670, 738, 343, 336},
        {8, 758, 86, 183, 54, 102, 188, 834, 327, 259, 516, 22, 61},
        {113, 749, 137, 31, 851, 85, 353, 457, 248, 414, 233, 160},
        {515, 767, 566, 145, 67, 143, 920, 945, 757, 262, 536, 5},
        {51, 84, 966, 882, 754, 967, 444, 479, 629, 116, 760, 729},
        {627, 60, 978, 736, 653, 406, 803, 983, 306, 825, 979, 644},
        {10, 225, 495, 524, 561, 165, 962, 751, 606, 181, 71, 475},
        {419, 543, 311, 505, 96, 403, 318, 894, 990, 134, 201, 993}
    };

    *pMinimum = getMinimum(columns, NUM_OF_COLUMNS);
    printf("\n%d", *pMinimum);
    *pMaximum = getMaximum(columns, NUM_OF_COLUMNS);
    printf("\n%d", *pMaximum);
    *pAverage = getAverage(columns, NUM_OF_COLUMNS);
    printf("\n%f", *pAverage);

    printPointerArray(rows, NUM_OF_ROWS);
    printPointerArray(columns, NUM_OF_COLUMNS);
    // printf()

    return 0;
}