// setbuf(stdout, buf) sleep(1) printf test
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    char buffer[100] = {0};
    setbuf(stdout, buffer); // Set buffer for stdout
    //setbuf(stdout, NULL); // Unbuffered output

    printf("Hello World!\n");
    fflush(stdout); // Flush the buffer to ensure output is printed immediately
    sleep(1); // Sleep for 1 second
    printf("This is a test of setbuf and sleep.\n");
    sleep(1);
    printf("End of test.\n");

    return 0;
}