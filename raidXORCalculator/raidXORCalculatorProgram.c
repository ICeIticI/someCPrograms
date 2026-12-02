/*
Author: Celtic
Date: 11/25/26
Revision: v1.1
Goal: Extract bit values using a mask
*/

#include <stdio.h>

int main() {

    unsigned char status = 0b10111011;

    unsigned int mask1 = 0x07; // moves 7 positions left, to the first position.
    unsigned int mask2 = 0x01 << 6;
    unsigned int mask3 = 0x01 << 5;
    printf("%d", status & mask1);

    if (status == 0x00000111) {
        printf("Disk Failure.");
    } else if (status == 0x00111000) {
        printf("Transmission Error.");
    } else if (status == 0x11000000) {
        printf("Server Busy, Please Try Later.")
    }

    return 0;
}