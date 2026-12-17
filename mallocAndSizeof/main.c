/*
Author: Celtic
Date: 12/16/26
Revision: v1.0
Goal: Explore the benefits of malloc and sizeof.
*/

#include <stdio.h>
#include <stdlib.h>

int main() {
    

    int* myPtr = malloc(-1);
    printf("%p", myPtr); // Prints 0000000000000000 or NULL

    return 0;
}