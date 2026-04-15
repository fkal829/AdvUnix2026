// pthread signal not safe example
// signal handler에서 printf()는 안전하지 않음
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; // thread간의 mutex 공유를 위해 글로벌하게 선언

void signal_handler(int signum) {
    // printf()는 signal handler에서 안전하지 않음
    pthread_mutex_lock(&mutex);
    printf("Received signal: %d\n", signum); // 위험한 코드
    pthread_mutex_unlock(&mutex);
}   

int main() {
    // SIGINT (Ctrl+C) 시그널 핸들러 등록
    signal(SIGINT, signal_handler);

    printf("Press Ctrl+C to trigger the signal handler...\n");

    // 무한 루프
    // i가 100이면 while 루프를 빠져나가도록 설정
    int i = 0;
    while (1) {
        pthread_mutex_lock(&mutex);
        printf("Main thread: %d\n", i);
        if (i++ >= 100) break;
        sleep(1);
        pthread_mutex_unlock(&mutex);
    }

    return 0;
}