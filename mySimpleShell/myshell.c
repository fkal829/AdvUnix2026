// A simple shell implementation in C
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#define MAX_INPUT_SIZE 1024
#define MAX_ARGS 64

void parse_input(char* input, char** args) {
    char* token = strtok(input, " \t\n");
    int i = 0;
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL; // Null-terminate the argument list
}

int main() {
    char input[MAX_INPUT_SIZE];
    char* args[MAX_ARGS];

    while (1) {
        printf("myshell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // EOF
        }

        parse_input(input, args);

        if (args[0] == NULL) {
            continue; // Empty command
        }

        if (strcmp(args[0], "exit") == 0) {
            break; // Exit the shell
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            continue;
        } else if (pid == 0) {
            // Child process
            execvp(args[0], args);
            perror("execvp"); // If execvp returns, it must have failed
            exit(EXIT_FAILURE);
        } else {
            // Parent process
            wait(NULL); // Wait for the child to finish
        }
    }

    return 0;
}