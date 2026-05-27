// int add (int a, int b)
#include <stdio.h>

int add(int a, int b) {
    return a + b;
}

int main() {
    int i = 10;
    int j = 20;
    int res = add(i, j);
    printf("Result: %d\n", res);
    return 0;
}