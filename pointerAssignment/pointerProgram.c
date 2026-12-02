/*
Author: Celtic
Date: 11/4/26
Revision: v1.0
Goal: Sort an unsorted array (in both ascending and descending order) via poiner arrays.
*/

#include <stdio.h>

#define ARRAY_SIZE 10
int intArray[ARRAY_SIZE];
int exitFlag = 0;

int result;

int** newPointerArray(int normalArray[], int size, int* pArray[]) {
    for(int i = 0; i <= size; i++) {
        pArray[i] = &normalArray[i];
    }

    return pArray;
}

/* Prints an array in a neat format */
void printArray(int arr[], int size) {
    printf("\n{ ");
    for (int i = 0; i <= size - 1; i++) { // Subtracting 1 because size starts counting from 1 not 0.
        printf("[%d] = %d, ", i, arr[i]);
    }
    printf("}");
}

/* Prints an array in a neat format */
void printPointerArray(int* arr[], int size) {
    printf("\n{ ");
    for (int i = 0; i <= size - 1; i++) { // Subtracting 1 because size starts counting from 1 not 0.
        printf("[%d] = %d, ", i, *arr[i]);
    }
    printf("}");
}

int collectInput(char* input) {
    printf("\nEnter an integer, and I'll add it to a table, then sort all integers in the array in both ascending and descending format: ");

    fgets(input, 10, stdin);

    // When the user is done, they could press e to escape
    if (input[0] == 'e' || input[0] == 'E') {
        // Exit program:
        exitFlag = 1;

    } else if (!sscanf(input, "%d", &result) == 1) { // Making sure input is actually a number:
        printf("\nInvalid input. Please enter an integer.");
        collectInput(input); // recursion to make them re-enter.
    }
    // Valid number was entered, and the function can now end.
    return result;
}


// I decided to use Bubble Sort for the sorting process as I thought it would be a very efficient way to do it.

/* Swaps two given elements of a *pointer* array. */
void swapPointerElements(int* pArray[], int i1, int i2) {
    int* tempData;

    tempData = pArray[i2];
    pArray[i2] = pArray[i1];
    pArray[i1] = tempData;
}

/* Each iteration, the Bubble Sort checks if the next index is smaller than the current, and swaps if so. It will iterate through the array until all numbers are sorted. */
void bubbleSort(int* pArray[], int size, int reverseFlag) {
    int swapFlag = 0; // Tracks if a swap happens, because if not then we determined the array is fully sorted.
    
    for(int i = 0; i <= size - 1; i++) { // Subtracting 1 because size starts counting from 1 not 0.
        swapFlag = 0;

        // Checking if a swap needs to happen

        if (!reverseFlag) { // Ascending
            for(int i2 = 0; i2 < size - 1; i2++) { // Subtracting 1 because size starts counting from 1 not 0.
                if (*pArray[i2+1] < *pArray[i2]) {
                    swapFlag = 1;
                    swapPointerElements(pArray, i2, i2+1);
                }
            }
        } else { // Descending
            for(int i2 = size - 1; i2 >= 0; i2--) { // Subtracting 1 because size starts counting from 1 not 0.
                if (*pArray[i2+1] > *pArray[i2]) {
                    swapFlag = 1;
                    swapPointerElements(pArray, i2, i2+1);
                }
            }
        }
        if (swapFlag != 1) {break;} // If a swap didn't happen then its fully sorted and we can break out.
    }

}

int main() {

    char input[10]; // The holding place for the input. sscanf stores the result in target if its a number.

    for (int i = 0; i < ARRAY_SIZE; i++) {
        result = collectInput(input);
        if (exitFlag) {break;}

        intArray[i] = result;
    }

    printf("\nUnsorted array:");
    printArray(intArray, ARRAY_SIZE);

    // Sorting in ascending order via pointer array:
    int* ascendingPArray[ARRAY_SIZE];
    newPointerArray(intArray, ARRAY_SIZE, ascendingPArray);
    bubbleSort(ascendingPArray, ARRAY_SIZE, 0);

    printf("\nSorted array (ascending):");
    printPointerArray(ascendingPArray, ARRAY_SIZE);

    int* descendingPArray[ARRAY_SIZE];
    newPointerArray(intArray, ARRAY_SIZE, descendingPArray);
    bubbleSort(descendingPArray, ARRAY_SIZE, 1);

    printf("\nSorted array (descending):");
    printPointerArray(descendingPArray, ARRAY_SIZE);

    return 0;
}