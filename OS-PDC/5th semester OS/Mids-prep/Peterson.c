/*
Deadlock:
        remove the exit section of both threads, this would result in both threads waiting indefinitly, thats a deadlock
        livelock: diff code file (infinite loop of processes changing their states (the flag varaible represents the states btw))
        starvation: put a delay before the critical section in one thread, making the other thread automatically dominate
        race condition: comment out the while loops (busy wait) and therefore both threads basically race towards the critical section with no proper check and balance
*/



#include <stdio.h>
#include <pthread.h>
#include <stdbool.h>

bool flag[2] = {false, false};
int turn;
int shared_variable = 0;

void* increment(void* arg) {
    flag[0] = true; // want of the thread
    turn = 1;       // actually kiski turn hai
    while (flag[1] && turn == 1);
    // Critical Section
    shared_variable++;
    printf("Increment: %d\n", shared_variable);
    flag[0] = false;
    return NULL;
}

void* decrement(void* arg) {
    flag[1] = true;
    turn = 0;
    while (flag[0] && turn == 0);
    // Critical Section
    shared_variable--;
    printf("Decrement: %d\n", shared_variable);
    flag[1] = false;
    return NULL;
}

int main() {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, decrement, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Final value: %d\n", shared_variable); // Should be 0 if balanced
    return 0;
}
