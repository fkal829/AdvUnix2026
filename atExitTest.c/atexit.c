// atexit test code
#include <stdio.h>
#include <stdlib.h>

void cleanup(void) {
    printf("Cleaning up...\n");
}

int main() {
    atexit(cleanup);
    printf("Main function running...\n");
    return 0;
}