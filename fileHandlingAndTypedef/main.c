/*
Author: Celtic
Date: 11/18/26
Revision: v1.0
Goal: Have two text files that are formatted like inventories, read each line into a struct, 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


#define NAME_ARRAY_SIZE 20
#define TOOLS_ARRAY_SIZE 15

typedef struct {
    int id;
    char name[NAME_ARRAY_SIZE];
    int quantity;
} INV_REC;
INV_REC records[TOOLS_ARRAY_SIZE];

INV_REC searchForRecord(int input) {
    // int i = 0;
    char line[256]; // the current line of the file. Gets changed each iteration to the current line.
    for (int i = 0; i < TOOLS_ARRAY_SIZE; i++) {
        if (records[i].id == input) {
            return records[i];
        }
    }
    printf("WARNING: No record found for record number: %d.", input);
}

void initGameArray() {
    for (int i = 0; i < TOOLS_ARRAY_SIZE; i++) {
    records[i].id = 0;
    // records[i].name = "";
    records[i].quantity = 0;
    }
}


int result;
int exitFlag = 0;

int collectInput(char* input) {
    printf("\nPlease enter an ID for a record, or press 'E' to escape: ");

    fgets(input, 10, stdin);

    // When the user is done, they could press e to escape
    if (input[0] == 'e' || input[0] == 'E') {
        // Exit program:
        exitFlag = 1;

    // Making sure input is actually a number:
    } else if (!sscanf(input, "%d", &result) == 1) {
        printf("\nInvalid input. Please enter an integer.");
        collectInput(input); // recursion to make them re-enter.
    }
    // Valid number was entered, and the function can now end.
    return result;
}

void readFile(FILE* file) {
    char line[256]; // the current line of the file. Gets changed each iteration to the current line.
    int i = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        
        char* token = strtok(line, " ");
        int id = atoi(token);
        
        token = strtok(NULL, " ");
        char name[sizeof(token)];
        strcpy(name, token);
        
        token = strtok(NULL, " ");
        int quantity = atoi(token);
        
        
        records[i].id = id;
        strcpy(records[i].name, name);
        records[i].quantity = quantity;
        printf("%s, ", records[i].name);
        i++;
    }
}

/* Swaps two given elements of an array. */
void swapPointerElements(INV_REC array[], int i1, int i2) {
    INV_REC tempData;

    tempData = array[i2];
    array[i2] = array[i1];
    array[i1] = tempData;
}

void bubbleSort(INV_REC list[], int size, int reverseFlag) {
    int swapFlag = 0; // Tracks if a swap happens, because if not then we determined the array is fully sorted.
    
    for(int i = 0; i <= size - 1; i++) { // Subtracting 1 because size starts counting from 1 not 0.
        swapFlag = 0;

        // Checking if a swap needs to happen

        if (!reverseFlag) {
            // Ascending
            for(int i2 = 0; i2 < size - 1; i2++) { // Subtracting 1 because size starts counting from 1 not 0.
                if (list[i2+1].id && list[i2+1].id < list[i2].id) {
                    swapFlag = 1;
                    swapPointerElements(list, i2, i2+1);
                }
            }
        } else {
            // Descending
            for(int i2 = size - 1; i2 >= 0; i2--) { // Subtracting 1 because size starts counting from 1 not 0.
                if (list[i2+1].id > list[i2].id) {
                    swapFlag = 1;
                    swapPointerElements(list, i2, i2+1);
                }
            }
        }

        if (swapFlag != 1) {break;} // If a swap didn't happen then its fully sorted and we can break out.
    }

}

void listRecords(int reverseSortBool) {

    bubbleSort(records, TOOLS_ARRAY_SIZE, reverseSortBool);

    printf("\n");
    for (int i = 0; i < TOOLS_ARRAY_SIZE; i++) {
        if (records[i].id <= 0) {continue;}

        printf("\tID OF GAME: %d | NAME OF GAME: %s | RANKING: %d\n", records[i].id, records[i].name, records[i].quantity);
    }
}

int main() {
    initGameArray();

    FILE* invFile1 = fopen("invFile1.txt", "r");
    FILE* invFile2 = fopen("invFile2.txt", "r");
    if (invFile1 == NULL) {
        printf("Error opening file");
        return 1;
    }

    readFile(invFile1);
    fclose(invFile1);

    readFile(invFile2);
    fclose(invFile2);

    printf("\nAscending order:");
    listRecords(0);
    printf("\nDescending order:");
    listRecords(1);

    char* input;

    while (!exitFlag) {
        result = collectInput(input);
    
        INV_REC chosenGame = searchForRecord(result);
        if (chosenGame.id <= 0) {continue;}

        printf("\tID OF GAME: %d | NAME OF GAME: %s | RANKING: %d", chosenGame.id, chosenGame.name, chosenGame.quantity);
    }
    
    return 0;
}