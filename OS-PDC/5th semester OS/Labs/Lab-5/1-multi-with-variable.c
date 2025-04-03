#include <stdio.h>      // Include standard input/output functions
#include <pthread.h>    // Include POSIX threads functions
#include <unistd.h>     // Include standard symbolic constants and types (for getpid())

#define NUM_THREADS 4   // Define the number of threads to create
int varg = 0;           // Declare a global variable 'varg' initialized to 0

void *thread_function(void *arg) {
    int thread_id = *(int *)arg;   // Retrieve thread ID from argument

    int varl = 0;                  // Declare a local variable 'varl' initialized to 0
    varg++;                        // Increment the global variable 'varg'
    varl++;                        // Increment the local variable 'varl'
    printf("Thread %d is executing the global value is %d: local value is %d:   process id %d:: Thread id: %lu   \n",
           thread_id, varg, varl, getpid(), pthread_self());  // Print thread info
    return NULL;                   // Exit the thread
}

int main() {
    pthread_t threads[NUM_THREADS];    // Declare an array to hold thread identifiers
    int thread_args[NUM_THREADS];      // Declare an array for thread arguments

    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_args[i] = i;                                        // Assign thread ID
        pthread_create(&threads[i], NULL, thread_function, &thread_args[i]);  // Create a new thread
    }

    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);    // Wait for each thread to finish
    }
    printf("Main is executing the global value is %d::    Process ID %d: \n",
           varg, getpid(), pthread_self());  // Print main thread info (Note: Missing format specifier for pthread_self())
    return 0;   // Exit the program
}
