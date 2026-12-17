/*
Author: Celtic
Date: 12/16/26
Revision: v1.0
Goal: Accept a binary number input of 7 digits, then go through and do the XOR calculation on each bit and figure out the missing 8th bit to make a byte, to make a word from it.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BITS_ARRAY_SIZE 30
char bits[BITS_ARRAY_SIZE]; // Before we know its a valid binary number, we check for faults via a string.

int exitFlag;

int charToInt(char c) {
    return c - '0';
}

/* Returns XOR result of a and b. */
int XORCalculation(int a, int b) {
    // printf("\t %d %d\n", a, b);
    printf("result: %d\n", a^b);
    return a ^ b;
}

/* When considering whitespaces in binary numbers, we need to filter them out. This function will find the next index of an array thats not whitespace. */
int findNextBinaryIndex(char arr[], int current_index, int arr_size) {
    for (int i = current_index; i < arr_size; i++) {
        if (arr[i] != ' ') {
            return charToInt(arr[i]);
        }
    }
}

/* Will go through a binary number and do XOR caculations to figure out what the next digit should be. */
int calculateNextBinaryDigit(char arr[], int arr_size) {
    int result = -1; // when we find our first binary number, -1 will flag us to change it to that.
    for (int i = 0; i < arr_size -1; i++) { // don't wanna iterate on the last index because the function looks to the next index which will be garbage to us.
        if (arr[i] == ' ') {continue;}

        if (result == -1) {result = charToInt(arr[0]);} // found the first binary, so from now on it will only be result of XOR calculations.
        int b = findNextBinaryIndex(arr, i+1, arr_size);
        printf("\t %d %d\n", result, b);

        result = XORCalculation(result, b);
    }

    // Now we have the digit we need and can complete the byte.
    return result;
}

/* Handles receiving the user's input for a binary number */
int receiveInput() {
    printf("Please enter a 7-digit binary number: \n");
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

    while(exitFlag != -1) {
        if (receiveInput() == 0) {continue;}
        
        char fullByte[8]; // The complete byte once it receives the check bit
        strcpy(fullByte, bits);
        
        fullByte[7] = calculateNextBinaryDigit(bits, strlen(bits)) + '0';
        printf("check bit: %c\n", fullByte[7]);
        printf("Full byte: %d\n", atoi(fullByte));
    }
    return 0;
}