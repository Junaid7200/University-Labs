#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

int shared_variable = 0;
sem_t semaphore;

void* increment(void* arg) {
    sem_wait(&semaphore);   // sem_wait blocks the thread if semaphore = 0
    shared_variable++;
    printf("Increment: %d\n", shared_variable);
    
    
    return NULL;
}

void* decrement(void* arg) {
    sem_wait(&semaphore);
    shared_variable--;
    printf("Decrement: %d\n", shared_variable);
    sem_post(&semaphore);
    return NULL;
}

int main() {
    sem_init(&semaphore, 0, 1);
    pthread_t t1, t2;

    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, decrement, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Final value: %d\n", shared_variable);
    sem_destroy(&semaphore);
    return 0;
}
