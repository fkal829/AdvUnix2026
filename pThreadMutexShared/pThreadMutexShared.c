// multi process mutex.c
// Parent Child Process Mutex Example
// Compile with: gcc -o pThreadMutexShared pThreadMutexShared.c -lpthread
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>
#include <sys/mman.h>

typedef struct {
    pthread_mutex_t mutex;
    int counter;
} shared_data_t;

int main() {
    // Create shared memory for the mutex and counter
    shared_data_t *shared_data = mmap(NULL, sizeof(shared_data_t),
                                    PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (shared_data == MAP_FAILED) {
        perror("mmap");
        exit(EXIT_FAILURE);
    }

    // Initialize the mutex
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_setpshared(&attr, PTHREAD_PROCESS_SHARED);
    pthread_mutex_init(&shared_data->mutex, &attr);
    shared_data->counter = 0;

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    } else if (pid == 0) { // Child process
        for (int i = 0; i < 5; i++) {
            pthread_mutex_lock(&shared_data->mutex);
            shared_data->counter++;
            printf("Child: Counter = %d\n", shared_data->counter);
            pthread_mutex_unlock(&shared_data->mutex);
            sleep(1);
        }
        exit(EXIT_SUCCESS);
    } else { // Parent process
        for (int i = 0; i < 5; i++) {
            pthread_mutex_lock(&shared_data->mutex);
            shared_data->counter++;
            printf("Parent: Counter = %d\n", shared_data->counter);
            pthread_mutex_unlock(&shared_data->mutex);
            sleep(1);
        }
        wait(NULL); // Wait for child to finish
    }

    // Clean up
    pthread_mutex_destroy(&shared_data->mutex);
    munmap(shared_data, sizeof(shared_data_t));

    return 0;
}