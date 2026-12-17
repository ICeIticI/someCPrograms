/*
Author: Celtic
Date: 11/25/26
Revision: v1.1
Goal: Extract bit values using a mask.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BYTE_SIZE 8
char bits[BYTE_SIZE]; // Before we know its a valid binary number, we check for faults via a string.
int exitFlag;

/* Converts a char type to an int type. */
int charToInt(char c) {
    return c - '0';
}

/* Handles receiving the user's input for a binary number */
int receiveInput() {
    printf("Enter an 8-bit number ");
    scanf("%s", &bits);
    
    for (int i = 0; i < strlen(bits) -1; i++) {
        printf("%c\n", bits[i]);

        if (bits[i] == ' ') {
            continue; // allows whitespaces, keeps going
        } else if (bits[i] != '1' && bits[i] != '0') {
            printf("Invalid digit entered: %c. Please enter only binary digits (0 or 1). Additionally, only 7 digits will be considered for calculations.", bits[i]);
            return 0;
        }
    }
    return 1;
}

int main() {

    unsigned char status = 0b10111011;
    
    unsigned int mask1 = 0x07; // moves 7 positions left, to the first position.
    unsigned int mask2 = 0x01 << 6;
    unsigned int mask3 = 0x01 << 5;

    printf("%d\n", status & mask1);

    while (exitFlag != -1) {

        if (receiveInput() == 0) {continue;}

        for (int i = 0; i < BYTE_SIZE; i++) {
            int num = charToInt(bits[i]);

        }
        

        if (status == 0x00000111) {
            printf("Disk Failure.");
        } else if (status == 0x00111000) {
            printf("Transmission Error.");
        } else if (status == 0x11000000) {
            printf("Server Busy, Please Try Later.");
        }
    }


    return 0;
}