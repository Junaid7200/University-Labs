#include <pthread.h>
#include <stdio.h>

int shared_variable = 0;
pthread_mutex_t lock;

void* increment(void* arg) {
    pthread_mutex_lock(&lock);
    shared_variable++;
    printf("Increment: %d\n", shared_variable);
    pthread_mutex_unlock(&lock);
    return NULL;
}

void* decrement(void* arg) {
    pthread_mutex_lock(&lock);
    shared_variable--;
    printf("Decrement: %d\n", shared_variable);
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main() {
    pthread_mutex_init(&lock, NULL);
    pthread_t t1, t2;

    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, decrement, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Final value: %d\n", shared_variable);
    pthread_mutex_destroy(&lock);
    return 0;
}
