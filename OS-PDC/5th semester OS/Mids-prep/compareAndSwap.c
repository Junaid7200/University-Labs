/*
before the critical section, check if the shared variable (used as a lock basically) is as expected or not?
generally, if its 0 (the return value of the compare and swap function) then it means unlocked, if its 1, then its locked

*/
#include <pthread.h>
#include <stdio.h>

int shared_variable = 0;
int lock = 1;

int compare_and_swap(int *ptr, int expected, int new_value) {
    int old = *ptr;
    if (old == expected) { 
        *ptr = new_value;   // makes the lock = 1 so it becomes 'unexpected' for process2, hence blocking it and keeping it  in the while loop
    }
    return old;
}

void* increment(void* arg) {
    while (!compare_and_swap(&lock, 0, 1));
    shared_variable++;
    printf("Increment: %d\n", shared_variable);
    lock = 0;
    return NULL;
}

void* decrement(void* arg) {
    while (!compare_and_swap(&lock, 0, 1));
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
