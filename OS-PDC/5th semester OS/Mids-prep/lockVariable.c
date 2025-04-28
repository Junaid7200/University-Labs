#include <pthread.h>
#include <stdio.h>

int shared_variable = 0;
int lock = 0;   // 0 is unlockk and 1 is locked

void* increment(void* arg) {
    while (lock == 1); // Busy-wait until lock is released
    lock = 1;
    shared_variable++;
    printf("Increment: %d\n", shared_variable);
    lock = 0;
    return NULL;
}

void* decrement(void* arg) {
    while (lock == 1);
    lock = 1;
    shared_variable--;
    printf("Decrement: %d\n", shared_variable);
    lock = 0;
    return NULL;
}

int main() {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, decrement, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Final value: %d\n", shared_variable);
    return 0;
}


// this solution isn't atomic so this ain't guaranteed mutual exclusion. btw, atomic means : an atomic operation is one that is indivisible—meaning it either completes entirely or doesn’t happen at all. No other operation can observe or interfere with it in the middle of its execution.
