#include <pthread.h>
#include <stdio.h>

int shared_variable = 0;
int turn = 0;

void* increment(void* arg) {
    while (turn != 0);
    shared_variable++;
    printf("Increment: %d\n", shared_variable);
    turn = 1;
    return NULL;
}

void* decrement(void* arg) {
    while (turn != 1);
    shared_variable--;
    printf("Decrement: %d\n", shared_variable);
    turn = 0;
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



// gotta wait for the other thread to complete in order for the next one to start, reducing throughput