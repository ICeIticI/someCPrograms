/*
Author: Celtic
Date: 11/24/26
Revision: v1.1
Goal: Modify previous binary search program to run/repeat off recursion instead of iteration or loops.
*/

#include <stdio.h>

int first;
int middle;
int last;
int sortedArray[100];

int target; // the inputted number we are trying to find in the array.
int counter; // counts each iteration when trying to find target.

int exitFlag = 0; // when 'E' is inputted, this turns true and will exit the program.

/* With a given array, it will generate values from start to end. */
void generateArray(int array[], int start, int end) {
    for (int i = start; i <= end; i++) {
        array[i-1] = i;
    }
}

void binarySearch(int target, int array[], int arraySize) {
    counter++;
    printf("\n\tAmount of checks performed: %d", counter);
    // Either found or not found:
    if (array[first] > array[last]) {
        // No result found!
        printf("\n\tNo reuslt found for %d!", array[last]);
        return;
    } else if (target == array[middle]) {
        // Found our target!
        printf("\n\tResult found: %d", array[middle]);
        return;
    }


    // The number is either in the first or second half:
    if (target > array[middle]) {
        // Second half:
        printf("\n\t%d is between %d and %d!", target, array[middle], array[last]);

        first = middle + 1;
        middle = (first + last) / 2;
        binarySearch(target, array, arraySize/2); // recurses the function on the second half
    } else if (target < array[middle]) { 
        // First half:
        printf("\n\t%d is between %d and %d!", target, array[first], array[middle]);

        last = middle - 1;
        middle = (first + last) / 2;
        binarySearch(target, array, arraySize/2); // recurses the function on the first half
    }
    
}

/* Recursive function that checks the input provided. Will repeat until 'e' is pressed. */
void collectInput(char* input) {
    printf("\nEnter a number between 1 and 100 and I'll find it. You can also press 'E' to escape: ");

    fgets(input, 10, stdin);

    // When the user is done, they could press e to escape
    if (input[0] == 'e' || input[0] == 'E') {
        // Exit program:
        exitFlag = 1;
        return;
    // Making sure input is actually a number:
    } else if (!sscanf(input, "%d", &target) == 1) {
        printf("\nInvalid input");
        collectInput(input); // recursion to make them re-enter.
    } else {
        // Valid number was entered, and the function can now end.
        first = 0;
        last = 100 -1;
        middle = (first + last) / 2;
        counter = 0;

        binarySearch(target, sortedArray, 100);
        collectInput(input);
    }
}

int main() {    

    char input[10]; // The holding place for the input. sscanf stores the result in target if its a number.
    generateArray(sortedArray, 1, 100);
    collectInput(input);
    return 0;
}