//fd를 쓰나 fd2를 쓰나 똑같다
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    int fd, fd2;

    fd = open("testfile.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }
    printf("Original fd: %d\n", fd);
    // 파일 디스키립터 복제
    int fd2 = dup(fd);
    if (fd2 < 0) {
        perror("Failed to duplicate file descriptor");
        close(fd);
        return EXIT_FAILURE;
    }
    printf("Duplicated fd: %d\n", fd2);
    write(fd, "Hello, World!\n", 14);
    write(fd2, "This is a test of dup.\n", 24);
    dup2(fd, STDOUT_FILENO); // 표준 출력으로 fd를 복제
    printf("This will be written to the file instead of the console\n");
    close(fd);
    close(fd2);
    return EXIT_SUCCESS;
}