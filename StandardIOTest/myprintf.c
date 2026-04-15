// My own printf implementation d (digit) and s (string) f (float) c (character)
#include <stdio.h>
#include <stdarg.h>
void myprintf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    
    const char *ptr = format;
    while (*ptr) {
        if (*ptr == '%') {
            ptr++;
            switch (*ptr) {
                case 'd': {
                    int num = va_arg(args, int);
                    printf("%d", num);
                    break;
                }
                case 's': {
                    char *str = va_arg(args, char*);
                    printf("%s", str);
                    break;
                }
                case 'f': {
                    double num = va_arg(args, double);
                    printf("%f", num);
                    break;
                }
                case 'c': {
                    char ch = (char)va_arg(args, int); // char is promoted to int
                    printf("%c", ch);
                    break;
                }
                default:
                    printf("Unknown format specifier: %%%c\n", *ptr);
            }
        } else {
            putchar(*ptr);
        }
        ptr++;
    }
    
    va_end(args);
}
int main() {
    myprintf("Hello %s! Your score is %d and your average is %f. Your grade is %c.\n", "Alice", 95, 89.5, 'A');
    return 0;
}
