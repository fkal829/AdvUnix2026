// SIGALRM Repetition Test
// This test verifies that the SIGALRM signal can be received multiple times.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>

void handler(int signum) {
    printf("Clock Tick!!\n");
}

int main() {

    struct itimerval timer;
    printf("Starting SIGALRM Repetition Test...\n");
    signal(SIGALRM, handler);
    timer.it_value.tv_sec = 1; // First alarm after 1 second
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 1; // Subsequent alarms every 1 second
    timer.it_interval.tv_usec = 0;
    setitimer(ITIMER_REAL, &timer, NULL);

    while(1) {
        pause(); // Wait for the signal to be delivered
    }
    return 0;
}