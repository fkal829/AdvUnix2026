// Orphan Process Example
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid == 0) {
        // Child process
        printf("Child process (PID: %d)\n", getpid());
        sleep(2); // Simulate some work
        printf("Child process finished\n");
        return 0;
    } else if (pid > 0) {
        // Parent process
        printf("Parent process (PID: %d)\n", getpid());
        sleep(5); // Wait for child to finish
        printf("Parent process exiting\n");
    } else {
        // Fork failed
        perror("fork");
        return 1;
    }

    return 0;
}