// Using USR1 and USR2 signals to implement a semaphore in C
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>

static volatile sig_atomic_t semaphore = 0; // Semaphore variable
static sigset_t