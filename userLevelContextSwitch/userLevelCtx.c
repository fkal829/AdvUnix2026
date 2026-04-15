// user level context switch test code using ucontext library
// This test verifies that user-level context switching using the ucontext library works correctly.
#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>

#define STACK_SIZE 8192
#define MAX_TASK 3
#define TIME_SLICE 500000 // 500ms

// Task structure
typedef struct
{
    ucontext_t context;
    int id;
    char stack[STACK_SIZE]; // signal handler에서 사용할 스택 공간
    // int is_active;            // 상태 관리를 하겠다는 뜻
} TCB;

TCB taskQueue[MAX_TASK];
int readyQueue[MAX_TASK];
int currentTask = -1;
int front = 0, rear = 0; // 뽑아오는거: front, 넣는거: rear

void enqueue(int taskId)
{
    readyQueue[rear] = taskId;
    rear = (rear + 1) % MAX_TASK; // 원형 큐로 구현하여 인덱스가 배열 범위를 벗어나지 않도록 함(순환)
}

int dequeue()
{
    /*
    if (front == rear) {
        return -1; // Queue is empty
    }
    */
    int taskId = readyQueue[front];
    front = (front + 1) % MAX_TASK;
    return taskId;
}

void scheduler(int signum)
{
    int previousTask = currentTask;
    enqueue(previousTask);                                                          // 현재 실행 중인 태스크를 다시 큐에 넣음
    currentTask = dequeue();                                                        // 다음 태스크를 큐에서 뽑아옴
    swapcontext(&taskQueue[previousTask].context, &taskQueue[currentTask].context); // 컨텍스트 스위칭
}

void taskFunction(int id)
{
    int i = 0;
    while (1)
    {
        printf("Running Task %d: i: %d\n", id, i++); // 독립된 공간이라는 것을 확인하고 싶음!!
        fflush(stdout);                              // 출력 버퍼를 비워서 즉시 출력되도록 함
        pause();                                     // Yield to the scheduler
    }
}

int main()
{
    struct itimerval timer;
    signal(SIGALRM, scheduler); // SIGALRM 시그널이 발생하면 scheduler 함수가 호출됨

    // 태스크 초기화
    for (int i = 0; i < MAX_TASK; i++)
    {
        taskQueue[i].id = i;
        getcontext(&taskQueue[i].context);                        // 현재 컨텍스트를 가져옴
        taskQueue[i].context.uc_stack.ss_sp = taskQueue[i].stack; // 스택 설정
        taskQueue[i].context.uc_stack.ss_size = sizeof(taskQueue[i].stack);
        taskQueue[i].context.uc_link = NULL;                                    // 태스크가 종료되면 돌아갈 컨텍스트 없음
        makecontext(&taskQueue[i].context, (void (*)(void))taskFunction, 1, i); // 태스크 함수와 인자 설정
        enqueue(i);                                                             // 태스크를 준비 큐에 넣음
    }

    // 타이머 설정: TIME_SLICE마다 SIGALRM 시그널 발생
    timer.it_value.tv_sec = 0;
    timer.it_value.tv_usec = TIME_SLICE;
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = TIME_SLICE;
    setitimer(ITIMER_REAL, &timer, NULL);

    // 첫 번째 태스크 실행
    currentTask = dequeue();
    setcontext(&taskQueue[currentTask].context); // 첫 번째 태스크의 컨텍스트로 전환

    return 0;
}