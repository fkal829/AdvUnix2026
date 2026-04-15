// 가변 매개 변수 함수 예제: printDigit.c
#include <stdio.h>
#include <stdarg.h>

void printDigit(int count, ...) { // 가변은 ... 으로 표현
    va_list args;
    va_start(args, count);
    
    printf("Digits: ");
    for (int i = 0; i < count; i++) {
        int digit = va_arg(args, int);
        printf("%d ", digit);
    }
    printf("\n");

    va_end(args);
}
int main() {
    printDigit(5, 1, 2, 3, 4, 5);
    printDigit(3, 7, 8, 9);
    return 0;
}
