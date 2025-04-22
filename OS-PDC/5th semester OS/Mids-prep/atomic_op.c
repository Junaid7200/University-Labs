#include <stdatomic.h>
#include <pthread.h>
#include <stdio.h>

atomic_int shared_variable = 0;

void* increment(void* arg) {
    atomic_fetch_add(&shared_variable, 1); // Atomic increment
    // why not just use shared_varaible++ mate???
    return NULL;
}

void* decrement(void* arg) {
    atomic_fetch_sub(&shared_variable, 1); // Atomic decrement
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
