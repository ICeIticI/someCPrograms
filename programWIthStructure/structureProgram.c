/*
Author: Celtic
Date: 11/4/26
Revision: v1.0
Goal: Sort an unsorted array (in both ascending and descending order) via poiner arrays.
*/

#include <stdio.h>
#include <stdlib.h> // used for malloc function

int exitFlag = 0;
int result;

int collectInput(char* input) {
    printf("\nEnter a time: ");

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

typedef struct {
    int hours;
    int minutes;
    int seconds;   
} time;



time elapsedTime(time startTime, time endTime) {
    time* resultTime = malloc(sizeof(time));



    return *resultTime;
}

int main() {


    return 0;
}