/*
Author: Celtic
Date: 12/1/26
Revision: v1.1
Goal: Read from a text file.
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


int result;
int exitFlag = 0;

int collectInput(char* input) {
    printf("\nPlease enter an ID for a record: ");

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

void selectionSort(game list[], int size) {
    game tempData[size]; // Temporary holding array of the original array while we change the passed one.
    memcpy(tempData, list, sizeof(int) * size);

    int smallestIndex = 0; // The current smallest index when looping through the original list values.
    
    for(int i = 0; i <= size - 1; i++) { // Subtracting 1 because size starts counting from 1 not 0.
        // Retrieving smallest index:
        for(int i2 = size - 1; i2 >= 0; i2--) { // Subtracting 1 because size starts counting from 1 not 0.
            if (tempData[i2].id < tempData[smallestIndex]) {
                smallestIndex = i2;
            }
        }
    
        // We now know the smallest index after going through the whole table:
        list[i] = tempData[smallestIndex];
        tempData[smallestIndex] = INT_MAX; // Setting this to a very big number so there is no way it'll be passed when considering the next smallest number.
    }

}

void listRecords(int reverseSortBool) {

    selectionSort(games, GAMES_ARRAY_SIZE);

    for (int i = 0; i < GAMES_ARRAY_SIZE; i++) {
        printf("ID OF GAME: %d | NAME OF GAME: %s | RANKING: %d", games[i].id, games[i].name, games[i].ranking);
    }
}

int main() {
    FILE* favoriteGames = fopen("favoriteGames.txt", "r");
    if (favoriteGames == NULL) {
        printf("Error opening file");
        return 1;
    }

    readFile(favoriteGames);
    fclose(favoriteGames);

    listRecords(0);
    // listRecords(1);

    char* input;

    result = collectInput(input);

    game chosenGame = searchForRecord(result);
    printf("ID OF GAME: %d | NAME OF GAME: %s | RANKING: %d", chosenGame.id, chosenGame.name, chosenGame.ranking);
    
    return 0;
}