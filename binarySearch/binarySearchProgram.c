/*
Author: Celtic
Date: 11/3/26
Revision: v1.0
Goal: Apply the binary search when searching for a number in an array between 1-100 a user inputs.
*/

#include <stdio.h>

int first;
int middle;
int last;

int target; // the inputted number we are trying to find in the array.
int counter; // counts each iteration when trying to find target.

int exitFlag = 0; // when 'E' is inputted, this turns true and will exit the program.

/* Makes sure the input is an integer for the Binary Search, or allows to escape the program */
void collectInput(char* input) {
    printf("\nEnter a number between 1 and 100 and I'll find it. You can also press 'E' to escape: ");

    fgets(input, 10, stdin);

    // When the user is done, they could press e to escape
    if (input[0] == 'e' || input[0] == 'E') {
        // Exit program:
        exitFlag = 1;

    } else if (!sscanf(input, "%d", &target) == 1) { // Making sure input is actually a number:
        printf("\nInvalid input");
        collectInput(input); // recursion to make them re-enter.
    }
    // Valid number was entered, and the function can now end.
}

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

int main() {    

    char input[10]; // The holding place for the input. sscanf stores the result in target if its a number.

    int sortedArray[100];
    generateArray(sortedArray, 1, 100);

    while (exitFlag == 0) {
        collectInput(input);

        // At this point the user inputted a valid integer and we'll proceed with the Binary Search:

        first = 0;
        last = 100 -1;
        middle = (first + last) / 2;
        counter = 0;

        binarySearch(target, sortedArray, 100);
    }

    return 0;
}