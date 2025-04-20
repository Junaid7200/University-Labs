#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

#define BUFFER_SIZE 5  // Size of the shared buffer

int buffer[BUFFER_SIZE];  // Shared buffer
int count = 0;            // Number of items in the buffer

sem_t empty;              // Semaphore to count empty slots
sem_t full;               // Semaphore to count full slots
pthread_mutex_t mutex;    // Mutex to ensure mutual exclusion on buffer

// Producer function
void* producer(void* arg) {
    int item;
    for (int i = 0; i < 10; i++) {  // Producing 10 items
        item = i; // Produce an item (for simplicity, item = i)

        sem_wait(&empty);            // Wait if buffer is full
        pthread_mutex_lock(&mutex);   // Enter critical section

        // Add the item to the buffer
        buffer[count] = item;
        printf("Producer produced: %d\n", item);
        count++;

        pthread_mutex_unlock(&mutex); // Exit critical section
        sem_post(&full);              // Signal that buffer has a new item

        sleep(1); // Simulate time taken to produce an item
    }
    return NULL;
}

// Consumer function
void* consumer(void* arg) {
    int item;
    for (int i = 0; i < 10; i++) {  // Consuming 10 items
        sem_wait(&full);             // Wait if buffer is empty
        pthread_mutex_lock(&mutex);  // Enter critical section

        // Remove the item from the buffer
        item = buffer[count - 1];
        printf("Consumer consumed: %d\n", item);
        count--;

        pthread_mutex_unlock(&mutex); // Exit critical section
        sem_post(&empty);             // Signal that buffer has an empty slot

        sleep(1); // Simulate time taken to consume an item
    }
    return NULL;
}

int main() {
    pthread_t prod_thread, cons_thread;

    // Initialize semaphores and mutex
    sem_init(&empty, 0, BUFFER_SIZE);  // Start with all slots empty
    sem_init(&full, 0, 0);             // Start with buffer empty
    pthread_mutex_init(&mutex, NULL);

    // Create producer and consumer threads
    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    // Wait for both threads to finish
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Destroy semaphores and mutex
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}
