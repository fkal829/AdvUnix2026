// pthread-sigwait.c - SIGINT signal handling with pthreads
// SIGTERM signal handling example using pthreads
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>

void* signal_thread(void* arg) {
    sigset_t* set = (sigset_t*)arg;
    int sig;

    while (1) {
        // Wait for a signal to be delivered
        // sigwait() will unblock the thread when a signal in the set is received
        if (sigwait(set, &sig) == 0) {
            printf("Received signal: %d\n", sig);
            if (sig == SIGINT) {
                printf("Received SIGINT, exiting...\n");
                exit(0);
            }
            if (sig == SIGTERM) {
                printf("Received SIGTERM, exiting...\n");
                exit(0);
            }
        }
    }
    return NULL;
}

void* worker_thread(void* arg) {
    while (1) {
        printf("Worker thread is doing some work...\n");
        sleep(3);
    }
    return NULL;
}

int main() {
    pthread_t sig_thread, work_thread;
    sigset_t set;

    // Initialize the signal set and add SIGINT and SIGTERM
    sigemptyset(&set);
    sigaddset(&set, SIGINT);
    sigaddset(&set, SIGTERM);

    // Block the signals in the main thread so that they are handled by the signal thread
    pthread_sigmask(SIG_BLOCK, &set, NULL);

    // Create the signal handling thread
    pthread_create(&sig_thread, NULL, signal_thread, (void*)&set);
    
    // Create a worker thread to simulate some work
    pthread_create(&work_thread, NULL, worker_thread, NULL);

    // Wait for the threads to finish (in this case, they won't)
    pthread_join(sig_thread, NULL);
    pthread_join(work_thread, NULL);

    return 0;
}