// atExitTest.c
#include <stdio.h>
#include <stdlib.h>

int atexit_func1(void) {
    printf("First atexit function called.\n");
    return 0;
}

int atexit_func2(void) {
    printf("Second atexit function called.\n");
    return 0;
}

int main() {
    if (atexit(atexit_func1) != 0) {
        fprintf(stderr, "Failed to register atexit_func1\n");
        return EXIT_FAILURE;
    }
    if (atexit(atexit_func2) != 0) {
        fprintf(stderr, "Failed to register atexit_func2\n");
        return EXIT_FAILURE;
    }
    printf("Main function is running/exiting...\n");
    return EXIT_SUCCESS;
}