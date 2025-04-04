#include <stdio.h>          // Standard input/output functions
#include <pthread.h>        // again, the thread library

#define MAX 16              // Size of the array
#define NUM_THREADS 4       // Number of threads

int a[] = { 1, 5, 7, 10, 12, 14, 15, 18, 20, 22, 25, 27, 30, 64, 110, 220 }; // Array to sum
int sum[MAX] = { 0 };       // Array to store partial sums
int part = 0;               // Part index for threads

void *thread_function(void *arg) {
    int thread_id = *(int *)arg;       // Get thread ID from argument
    int thread_part = part++;          // Assign a unique part to this thread

    // Compute sum of assigned part
    for (int i = thread_part * (MAX / NUM_THREADS); i < (thread_part + 1) * (MAX / NUM_THREADS); i++) 
        sum[thread_part] += a[i]; 

    // Print the partial sum computed
    printf("Thread %d computed sum of part %d: %d\n", thread_id, thread_part, sum[thread_part]);

    return NULL;                       // Exit thread
}

int main() {
    pthread_t threads[NUM_THREADS];    // Array to hold thread identifiers
    int thread_args[NUM_THREADS];      // Arguments for threads

    // Create threads
    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_args[i] = i;                                            // Assign thread ID
        pthread_create(&threads[i], NULL, thread_function, &thread_args[i]);  // Create thread
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);                                // Join threads
    }

    int total_sum = 0;                                                 // Initialize total sum
    // Sum up partial sums from all threads
    for (int i = 0; i < NUM_THREADS; i++) 
        total_sum += sum[i]; 

    printf("in main Total sum: %d\n", total_sum);                      // Print total sum

    return 0;                                                          // Exit program
}
