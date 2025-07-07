#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 10
#define NUM_CONSUMERS 3
#define ITEMS_TO_PRODUCE 30  // Total items to be produced

// Shared buffer
int buffer[BUFFER_SIZE];
int count = 0;  // Number of items in buffer
int in = 0;     // Index where producer will insert next
int out = 0;    // Index where consumer will remove next

// Synchronization variables
pthread_mutex_t mutex;
pthread_cond_t buffer_not_full;
pthread_cond_t buffer_not_empty;

// Flag to signal end of production
int production_complete = 0;

// Producer function
void* producer(void* arg) {
    for (int i = 0; i < ITEMS_TO_PRODUCE; i++) {
        // Generate a random integer
        int item = rand() % 100;
        
        // Acquire lock
        pthread_mutex_lock(&mutex);
        
        // Wait if buffer is full
        while (count == BUFFER_SIZE) {
            printf("Producer: Buffer full, waiting...\n");
            pthread_cond_wait(&buffer_not_full, &mutex);
        }
        
        // Add item to buffer
        buffer[in] = item;
        printf("Producer: Inserted item %d at position %d\n", item, in);
        in = (in + 1) % BUFFER_SIZE;
        count++;
        
        // Signal that buffer is not empty
        pthread_cond_signal(&buffer_not_empty);
        
        // Release lock
        pthread_mutex_unlock(&mutex);
        
        // Sleep for a short time
        usleep(rand() % 100000);
    }
    
    // Signal that production is complete
    pthread_mutex_lock(&mutex);
    production_complete = 1;
    // Wake up any waiting consumers to check the completion flag
    pthread_cond_broadcast(&buffer_not_empty);
    pthread_mutex_unlock(&mutex);
    
    printf("Producer: Finished producing items\n");
    return NULL;
}

// Consumer function
void* consumer(void* arg) {
    int id = *((int*)arg);
    free(arg);
    
    while (1) {
        pthread_mutex_lock(&mutex);
        
        // Wait if buffer is empty and production is not complete
        while (count == 0) {
            // If production is complete and buffer is empty, exit
            if (production_complete) {
                pthread_mutex_unlock(&mutex);
                printf("Consumer %d: No more items to consume, exiting\n", id);
                return NULL;
            }
            printf("Consumer %d: Buffer empty, waiting...\n", id);
            pthread_cond_wait(&buffer_not_empty, &mutex);
            
            // Check again after waking up
            if (count == 0 && production_complete) {
                pthread_mutex_unlock(&mutex);
                printf("Consumer %d: No more items to consume, exiting\n", id);
                return NULL;
            }
        }
        
        // Remove item from buffer
        int item = buffer[out];
        printf("Consumer %d: Removed item %d from position %d\n", id, item, out);
        out = (out + 1) % BUFFER_SIZE;
        count--;
        
        // Signal that buffer is not full
        pthread_cond_signal(&buffer_not_full);
        
        // Release lock
        pthread_mutex_unlock(&mutex);
        
        // Process the item (just a simulation)
        printf("Consumer %d: Processing item %d\n", id, item);
        usleep(rand() % 200000);  // Simulate processing time
    }
    
    return NULL;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Initialize synchronization objects
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&buffer_not_full, NULL);
    pthread_cond_init(&buffer_not_empty, NULL);
    
    // Create producer thread
    pthread_t producer_thread;
    if (pthread_create(&producer_thread, NULL, producer, NULL) != 0) {
        perror("Failed to create producer thread");
        exit(EXIT_FAILURE);
    }
    
    // Create consumer threads
    pthread_t consumer_threads[NUM_CONSUMERS];
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        int* id = malloc(sizeof(int));
        *id = i + 1;
        if (pthread_create(&consumer_threads[i], NULL, consumer, id) != 0) {
            perror("Failed to create consumer thread");
            exit(EXIT_FAILURE);
        }
    }
    
    // Wait for producer to finish
    pthread_join(producer_thread, NULL);
    
    // Wait for consumers to finish
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(consumer_threads[i], NULL);
    }
    
    // Clean up synchronization objects
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&buffer_not_full);
    pthread_cond_destroy(&buffer_not_empty);
    
    printf("All threads completed successfully\n");
    return 0;
}
