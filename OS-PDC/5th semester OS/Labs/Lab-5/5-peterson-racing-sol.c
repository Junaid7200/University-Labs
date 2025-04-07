#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#define NUM_ITERATIONS 100000
// Shared variables
int turn;       // turn decides which process should wait if both want to enter the critical section simultaneously
int flag[2];    // flag indicates if a thread/process wants to enter a critical section or not
int count=0;

// Critical section function
void critical_section(int process) {
    //printf("Process %d is in the critical section\n", process);
    //sleep(1); // Simulate some work in the critical section
    //usleep(1);
    if(process==0)
    {
        count--;
    }
    else
    {
        count++;
    }
   // printf("Process %d has updated count to %d\n", process, count);
    //printf("Process %d is leaving the critical section\n", process);
}

// Peterson's Algorithm function for process 0
void *process0(void *arg) {
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        flag[0] = 1;    // this is thread 0 indicating that it wants to enter the critical section
        turn = 1;       // this is thread 0 giving passing the priority over to thread 1
        while (flag[1]==1 && turn == 1) {   // this loop is checking if thread 1 also wanted to enter the critical section or not and also checking the priority. if true, this thread (thread 0) waits in this loop
            // Busy wait
        }
        // Critical section
        critical_section(0);    // if the while loop is false, it means that thread 1 does not want to access critical section and it doesnt't have priority. hence thread 0 accesses the critical section
        // Exit section
        flag[0] = 0;    // after using the critical section, thread 0 sets its own flag to 0 showing that it no longer wants to use the critical section
        //sleep(1);

    }
    pthread_exit(NULL);

}

// Peterson's Algorithm function for process 1
void *process1(void *arg) {
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        flag[1] = 1;
        turn = 0;
        while (flag[0] ==1 && turn == 0) {
            // Busy wait
        }
        // Critical section
        critical_section(1);
        // Exit section
        flag[1] = 0;
        //sleep(1);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t thread0, thread1;

    // Initialize shared variables
    flag[0] = 0;
    flag[1] = 0;
    // so neither of the threads want to enter the critical section initially
    turn = 0;   // thread 0 is given priority initally
    

    // Create threads
    pthread_create(&thread0, NULL, process0, NULL);
    pthread_create(&thread1, NULL, process1, NULL);

    // Wait for threads to finish
    pthread_join(thread0, NULL);
    pthread_join(thread1, NULL);

    printf("Final count: %d\n", count);

    return 0;
}