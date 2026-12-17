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
    char presence[5];
} INV_REC;
INV_REC records[TOOLS_ARRAY_SIZE];

INV_REC* findRecordById(int id) {
    for (int i = 0; i < TOOLS_ARRAY_SIZE; i++) {
        
        if (records[i].id == id) {
            return &records[i];
        }
    }
    return NULL;
}

int findNextEmptyArrayPos() {
    for (int i = 0; i < TOOLS_ARRAY_SIZE; i++) {
        if (records[i].id == 0) {
            return i;
        }
    }
}

void initArray() {
    for (int i = 0; i < TOOLS_ARRAY_SIZE; i++) {
    records[i].id = 0;
    // records[i].name = "";
    strcpy(records[i].presence, "");
    strcpy(records[i].name, "");
    records[i].quantity = 0;
    }
}


int result;
int exitFlag = 0;

void readFile(FILE* file, char signatureOfFile[]) {
    char line[256]; // the current line of the file. Gets changed each iteration to the current line.

    for (int i = findNextEmptyArrayPos(); fgets(line, sizeof(line), file) != NULL; i++) {
        
        char* token = strtok(line, " ");
        int id = atoi(token);
        
        token = strtok(NULL, " ");
        char name[sizeof(token)];
        strcpy(name, token);
        
        token = strtok(NULL, " ");
        int quantity = atoi(token);
        
        INV_REC* pMatchingRecord = findRecordById(id);
        // INV_REC* pMatchingRecord = &matchingRecord;
        
        if (pMatchingRecord != NULL) { // Record already exists, so we modify it

            strcat(pMatchingRecord->presence, "&");

            strcat(pMatchingRecord->presence, signatureOfFile);

            pMatchingRecord->quantity += quantity;

        } else { // New record
            strcat(records[i].presence, signatureOfFile);

            records[i].id = id;
            strcpy(records[i].name, name);
            records[i].quantity = quantity;
        }
        
    }
}

/* Swaps two given elements of an array. */
void swapPointerElements(INV_REC array[], int i1, int i2) {
    INV_REC tempData;

    tempData = array[i2];
    array[i2] = array[i1];
    array[i1] = tempData;
}

void listRecords() {

    printf("\n");
    for (int i = 0; i < TOOLS_ARRAY_SIZE; i++) {
        if (records[i].id <= 0) {continue;}

        printf("\tID OF ITEM: %d | NAME OF ITEM: %s | QUANTITY OF ITEM: %d | WAREHOUSE APPEARANCE(S): %s\n", records[i].id, records[i].name, records[i].quantity, records[i].presence);
    }
}

int main() {
    initArray();

    FILE* invFile1 = fopen("invFileA.txt", "r");
    FILE* invFile2 = fopen("invFileB.txt", "r");
    if (invFile1 == NULL) {
        printf("Error opening file");
        return 1;
    }

    readFile(invFile1, "A");
    fclose(invFile1);

    readFile(invFile2, "B");
    fclose(invFile2);

    // listRecords();

    // Merging data into a new text file
    FILE* combiendInvFile = fopen("combinedInvFile.txt", "w");
    for (int i = 0; i < TOOLS_ARRAY_SIZE; i++) {
        if (records[i].id == 0) {continue;}

        INV_REC currentRecord = records[i];

        fprintf(combiendInvFile, "%d %s %d %s\n", currentRecord.id, currentRecord.name, currentRecord.quantity, currentRecord.presence);
    }
    fclose(combiendInvFile);
    
    return 0;
}