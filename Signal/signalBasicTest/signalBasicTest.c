// SIGALLRM Basic Test
// This test verifies that the basic functionality of the SIGALLRM library is working correctly.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

void handler(int signum) {
    printf("SIGALRM received: %d\n", signum);
}
int main() {
    printf("Starting SIGALLRM Basic Test...\n");
    signal(SIGALRM, handler);
    alarm(2); // Set an alarm to go off in 2 seconds
    printf("Waiting for the alarm...\n");
    pause(); // Wait for the signal to be delivered
    printf("Exiting SIGALLRM Basic Test...\n");
    return 0;
}