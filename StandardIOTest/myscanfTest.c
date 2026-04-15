// setbuf scanf printf buf
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    char buffer[100];
    setbuf(stdin, buffer); // Set buffer for stdout

    printf("Enter a string: ");
    scanf("%s", buffer);
    printf("You entered: %s\n", buffer);

    return 0;
}