// unbuffered password input print * backspace
#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#define MAX_PASSWORD_LENGTH 100

int main() {
    struct termios old_termios, new_termios;
    char password[MAX_PASSWORD_LENGTH];
    // Get current terminal settings
    tcgetattr(STDIN_FILENO, &old_termios);
    new_termios = old_termios;
    // Disable echoing
    new_termios.c_lflag &= ~(ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);     
    printf("Enter your password: ");
    int index = 0;
    char ch;
    while ((ch = getchar()) != '\n' && index < MAX_PASSWORD_LENGTH - 1) {
        if (ch == 127 || ch == 8) { // Handle backspace
            if (index > 0) {
                index--;
                printf("\b \b"); // Move back, print space, move back again
                fflush(stdout);
            }
        } else {
            password[index++] = ch;
            printf("*"); // Print asterisk for each character entered
            fflush(stdout);
        }
    }
    password[index] = '\0'; // Null-terminate the password string
    printf("\n"); // Print newline after password input
    // Restore original terminal settings
    tcsetattr(STDIN_FILENO, TCSANOW, &old_termios);
    printf("Your password is: %s\n", password);
    return 0;

}