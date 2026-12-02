/*
Author: Celtic
Date: 9/22/26
Revision: v1.0
Goal: Apply Selection Sort -> program which sorts a randomized unsorted array into an array that is sorted from least to greatest
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h> // used for memcpy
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

void selectionSort(int list[], int size) {
    int tempData[size]; // Temporary holding array of the original array while we change the passed one.
    memcpy(tempData, list, sizeof(int) * size);

    int smallestIndex = 0; // The current smallest index when looping through the original list values.
    
    for(int i = 0; i <= size - 1; i++) { // Subtracting 1 because size starts counting from 1 not 0.
        // Retrieving smallest index:
        for(int i2 = size - 1; i2 >= 0; i2--) { // Subtracting 1 because size starts counting from 1 not 0.
            if (tempData[i2] < tempData[smallestIndex]) {
                smallestIndex = i2;
            }
        }
    
        // We now know the smallest index after going through the whole table:
        list[i] = tempData[smallestIndex];
        tempData[smallestIndex] = INT_MAX; // Setting this to a very big number so there is no way it'll be passed when considering the next smallest number.
    }

}

int main() {

    // Generating random array:

    srand(time(NULL)); // Sets rand seed.
    int myArraySize = rand() % (max - min + 1) + min; // Forces the random number to be between min and max.
    int myArray[myArraySize];

    generateRandomArray(myArray, myArraySize);

    // Selection Sort:

    printf("Unsorted array:");
    printArray(myArray, myArraySize); // Printing unsorted array.
    selectionSort(myArray, myArraySize); // Sorting array.
    printf("\nSorted array:");
    printArray(myArray, myArraySize); // Printing sorted array.

    return 0;
}