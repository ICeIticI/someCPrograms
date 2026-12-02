/*
Author: Celtic
Date: 12/1/26
Revision: v1.1
Goal: Read from a text file it's records, store the data via structs, and display it's outputs.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int id;
    char name[50];
    int ranking;
} game;

#define GAMES_ARRAY_SIZE 10
game games[GAMES_ARRAY_SIZE];

game searchForRecord(int input) {
    int i = 0;
    char line[256]; // the current line of the file. Gets changed each iteration to the current line.
    for (int i = 0; i < GAMES_ARRAY_SIZE; i++) {
        if (games[i].id == input) {
            return games[i];
        }
    }
    printf("WARNING: No record found for record number: %d.", input);
}

void initGameArray() {
    for (int i = 0; i < GAMES_ARRAY_SIZE; i++) {
    games[i].id = 0;
    // games[i].name = "";
    games[i].ranking = 0;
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
        int ranking = atoi(token);
        
        
        games[i].id = id;
        strcpy(games[i].name, name);
        games[i].ranking = ranking;
        printf("%s, ", games[i].name);
        i++;
    }
}

/* Swaps two given elements of an array. */
void swapPointerElements(game array[], int i1, int i2) {
    game tempData;

    tempData = array[i2];
    array[i2] = array[i1];
    array[i1] = tempData;
}

void bubbleSort(game list[], int size, int reverseFlag) {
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

    bubbleSort(games, GAMES_ARRAY_SIZE, reverseSortBool);

    printf("\n");
    for (int i = 0; i < GAMES_ARRAY_SIZE; i++) {
        if (games[i].id <= 0) {continue;}

        printf("\tID OF GAME: %d | NAME OF GAME: %s | RANKING: %d\n", games[i].id, games[i].name, games[i].ranking);
    }
}

int main() {
    initGameArray();

    FILE* favoriteGames = fopen("favoriteGames.txt", "r");
    if (favoriteGames == NULL) {
        printf("Error opening file");
        return 1;
    }

    readFile(favoriteGames);
    fclose(favoriteGames);

    printf("\nAscending order:");
    listRecords(0);
    printf("\nDescending order:");
    listRecords(1);

    char* input;

    while (!exitFlag) {
        result = collectInput(input);
    
        game chosenGame = searchForRecord(result);
        if (chosenGame.id <= 0) {continue;}

        printf("\tID OF GAME: %d | NAME OF GAME: %s | RANKING: %d", chosenGame.id, chosenGame.name, chosenGame.ranking);
    }
    
    return 0;
}