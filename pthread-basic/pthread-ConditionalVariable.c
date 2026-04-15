// pthread conditional variable example
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
int data = 0;

void* producer(void* arg) {
    for (int i = 0; i < 5; i++) {
        sleep(1); // 생산 시간 시뮬레이션
        pthread_mutex_lock(&mutex);
        data++;
        printf("Produced: %d\n", data);
        pthread_cond_signal(&cond); // 소비자에게 신호 보내기
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&mutex);
        while (data == 0) { // 데이터가 없으면 대기
            pthread_cond_wait(&cond, &mutex);   // unlock
        }
        // lock
        printf("Consumed: %d\n", data);
        data--;
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    pthread_t prod_thread, cons_thread;

    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    return 0;
}