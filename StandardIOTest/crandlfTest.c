// Carriage return and line feed test
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    printf("Hello World!\n");
    printf("Hello\rWorld!\r\n");
    printf("End of test.\r\n");
    printf("This is a test of carriage return and line feed.\n");
    return 0;
}