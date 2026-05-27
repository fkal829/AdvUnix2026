// USR1 USR2 Parent Child Process Synchronization using flag
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

static volatile sig_atomic_t sigflag; // set nonzero by sig handler()
static sigset_t newmask, oldmask, zeromask;

static void sig_usr(int signo) {
    sigflag = 1;
}

void charattime(char* str) {
    char* ptr;
    int c;

    setbuf(stdout, NULL); // unbuffered

    for (ptr = str; (c = *ptr++) != 0; ) {
        putc(c, stdout);
    }
}

void TELL_WAIT() {
    if (signal(SIGUSR1, sig_usr) == SIG_ERR) {
        perror("signal(SIGUSR1) error");
        exit(1);
    }
    if (signal(SIGUSR2, sig_usr) == SIG_ERR) {
        perror("signal(SIGUSR2) error");
        exit(1);
    }

    sigemptyset(&newmask);
    sigemptyset(&zeromask);
    sigaddset(&newmask, SIGUSR1);
    sigaddset(&newmask, SIGUSR2);

    // Block SIGUSR1 and SIGUSR2, and save current signal mask
    if (sigprocmask(SIG_BLOCK, &newmask, &oldmask) < 0) {
        perror("SIG_BLOCK error");
        exit(1);
    }
}

void TELL_PARENT(pid_t pid) {
    kill(pid, SIGUSR2); // tell parent we're done // kill -9 pid 랑 똑가틈
}

void WAIT_PARENT() {
    while (sigflag == 0) {
        sigsuspend(&zeromask); // wait for parent to send SIGUSR1
    }
    sigflag = 0;

    // Reset signal mask to original value
    if (sigprocmask(SIG_SETMASK, &oldmask, NULL) < 0) {
        perror("SIG_SETMASK error");
        exit(1);
    }
}

void TELL_CHILD(pid_t pid) {
    kill(pid, SIGUSR1); // tell child we're done
}

void WAIT_CHILD() {
    while (sigflag == 0) {
        sigsuspend(&zeromask); // wait for child to send SIGUSR2
    }
    sigflag = 0;

    // Reset signal mask to original value
    if (sigprocmask(SIG_SETMASK, &oldmask, NULL) < 0) {
        perror("SIG_SETMASK error");
        exit(1);
    }
}

int main() {
    pid_t pid;
    char str[100] = { 0 };
    // Initialize signal mask and handler
    TELL_WAIT();

    if ((pid = fork()) < 0) {
        perror("fork error");
        exit(1);
    } else if (pid > 0) { // parent
        for (int i = 0; i<10; i++) {
            charattime("output from parent\n");
            TELL_CHILD(pid); // tell child to go
            WAIT_CHILD(); // wait for child to finish
        }
    } else { // child (pid == 0)
        for (int i = 0; i < 10; i++) {
            //WAIT_PARENT(); // wait for parent to send SIGUSR1
            charattime("Output from child\n");
            //TELL_PARENT(getppid()); // tell parent we're done
        }
        exit(0);
    }

    return 0;
}