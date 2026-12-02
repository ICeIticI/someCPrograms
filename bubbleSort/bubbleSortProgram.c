/*
Author: Celtic
Date: 11/3/26
Revision: v1.0
Goal: Sort a randomized array via Bubble Sort -> Each iteration, check the current and next element (bubble) to see which one is larger, and if need be, swap them.
*/

#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int min = 2; // There should be at least 2 elements to make a list
int max = 15; // Not a crazy big number nor too small.

/* With a given array, it will generate random values based on the given size. */
void generateRandomArray(int array[], int arraySize) {
    for(int i = 0; i <= arraySize; i++) {
        array[i] = rand() % (max - min + 1) + min; // Forces the random number to be between min and max.;
    }
}

/* Prints an array in a neat format */
void printArray(int arr[], int size) {
    printf("\n{ ");
    for (int i = 0; i <= size - 1; i++) { // Subtracting 1 because size starts counting from 1 not 0.
        printf("[%d] = %d, ", i, arr[i]);
    }
    printf("}");
}

/* Swaps two given elements of an array. */
void swapPointerElements(int array[], int i1, int i2) {
    int tempData;

    tempData = array[i2];
    array[i2] = array[i1];
    array[i1] = tempData;
}

void bubbleSort(int list[], int size) {
    int swapFlag = 0; // Tracks if a swap happens, because if not then we determined the array is fully sorted.
    
    for(int i = 0; i <= size - 1; i++) { // Subtracting 1 because size starts counting from 1 not 0.
        swapFlag = 0;

        // Checking if a swap needs to happen
        for(int i2 = 0; i2 < size - 1; i2++) { // Subtracting 1 because size starts counting from 1 not 0.
            if (list[i2+1] && list[i2+1] < list[i2]) {
                swapFlag = 1;
                swapPointerElements(list, i2, i2+1);
            }
        }
        if (swapFlag != 1) {break;} // If a swap didn't happen then its fully sorted and we can break out.
    }

}

int main() {

    // Generating random array:

    srand(time(NULL)); // Sets rand seed.
    int myArraySize = rand() % (max - min + 1) + min; // Forces the random number to be between min and max.
    int myArray[myArraySize];

    generateRandomArray(myArray, myArraySize);

    // Bubble Sort:

    printf("Unsorted array:");
    printArray(myArray, myArraySize); // Printing unsorted array.
    bubbleSort(myArray, myArraySize); // Sorting array.
    printf("\nSorted array:");
    printArray(myArray, myArraySize); // Printing sorted array.

    return 0;
}