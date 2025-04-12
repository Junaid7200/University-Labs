#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>  // for sleep()
#include <time.h>
#include <stdlib.h>

#define BUFFER_SIZE 5
int buffer[BUFFER_SIZE];
int count = 0;  // Shared variable to track items in the buffer

// Declare semaphores and mutex
sem_t empty;  // Counts empty slots in the buffer
sem_t full;   // Counts filled slots in the buffer
pthread_mutex_t mutex;  // Binary semaphore (mutex) to protect the buffer

// Producer function
void *producer(void *arg) {
    while (1) {
        int item = rand() % 100;

        // Wait if no empty slots (empty <= 0)
        sem_wait(&empty);  // Decrease the count of empty slots

        // Ensure exclusive access to the buffer
        pthread_mutex_lock(&mutex);  
        // Critical section: adding an item to the buffer
        buffer[count] = item;
        count++;
        printf("Produced: %d, Buffer Count: %d\n", item, count);
        pthread_mutex_unlock(&mutex);  // Release the buffer

        // Signal that there is one more full slot
        sem_post(&full);

        sleep(1);  // Simulate production time
    }
    return NULL;
}

// Consumer function
void *consumer(void *arg) {
    while (1) {
        // Wait if no full slots (full <= 0)
        sem_wait(&full);  // Decrease the count of full slots

        // Ensure exclusive access to the buffer
        pthread_mutex_lock(&mutex);
        // Critical section: removing an item from the buffer
        int item = buffer[count - 1];
        count--;
        printf("Consumed: %d, Buffer Count: %d\n", item, count);
        pthread_mutex_unlock(&mutex);  // Release the buffer

        // Signal that there is one more empty slot
        sem_post(&empty);

        sleep(1);  // Simulate consumption time
    }
    return NULL;
}

int main() {
    pthread_t prod_thread, cons_thread;

    // Initialize semaphores
    sem_init(&empty, 0, BUFFER_SIZE);  // Initially all buffer slots are empty
    sem_init(&full, 0, 0);             // Initially no buffer slots are full
    pthread_mutex_init(&mutex, NULL);  // Initialize the mutex

    // Create producer and consumer threads
    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    // Join threads (not really necessary in an infinite loop)
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Destroy semaphores and mutex after use
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}



// 1.Describe the why/how 3 semaphores are used for synchronization between producer and consumer: 



// Explain the purpose of using semaphores in the producer-consumer problem. o 	Describe how the three semaphores are used to ensure proper synchronization between the producer and consumer. 
// 2.Insert comments for important sections of code/statements: 
// Add comments to the code to explain the role of each semaphore and how they contribute to synchronization. 
// 3.Replace line no. 52 with pthread_mutex_init(&mutex, NULL);: 
// Explain the purpose of initializing the mutex. o 	Update the code to ensure successful synchronization, including any other necessary changes. 
// Test the updated code to verify that the synchronization works correctly. 



// Purpose of Mutex Initialization:
// The mutex ensures that only one thread can modify the shared buffer at a time. By locking the mutex when accessing the buffer, we prevent race conditions.
// pthread_mutex_init(&mutex, NULL); initializes the mutex with default attributes (NULL). It ensures that no two threads can enter the critical section simultaneously, protecting shared resources (like the buffer and count).