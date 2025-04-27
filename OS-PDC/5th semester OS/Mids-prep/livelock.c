/*
This code demonstrates a situation of livelock using two threads. 
Each thread represents a process (`process_0` and `process_1`) that tries to toggle a shared flag based on a turn variable.
If it’s not the thread's turn (indicated by `turn`), it toggles its flag but never progresses to any useful work.
The `usleep` function is used to simulate a small delay, mimicking a scenario where both threads continuously change state 
in response to each other without making any actual progress. This results in a livelock, where both threads are active 
but stuck in an endless loop without advancing.
*/

#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

bool flag[2] = {true, true}; // Both flags start as true
int turn = 0;

void* process_0(void* arg) {
    while (1) {
        if (turn == 1) {
            flag[0] = !flag[0]; // Toggle without progressing
            usleep(100) ;        // Small delay to simulate livelock
        }
    }
}

void* process_1(void* arg) {
    while (1) {
        if (turn == 0) {
            flag[1] = !flag[1]; // Toggle without progressing
            usleep(100);        // Small delay to simulate livelock
        }
    }
}

int main() {
    pthread_t t0, t1;
    pthread_create(&t0, NULL, process_0, NULL);
    pthread_create(&t1, NULL, process_1, NULL);

    pthread_join(t0, NULL);
    pthread_join(t1, NULL);

    return 0;
}


















// Green: User processes (normal applications).
// Red: System (kernel) processes.
// Orange/Yellow: IO wait (time waiting for disk or network IO).
// Gray/Blue: Nice processes (low-priority tasks).