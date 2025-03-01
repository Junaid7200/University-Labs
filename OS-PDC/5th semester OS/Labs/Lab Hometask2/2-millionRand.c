// 1,000,000 random values in an array being added up using 4 threads (Question 3 part 4)
#include <stdio.h>
#include <pthread.h>
#include <time.h>
#include <stdlib.h>

// size of array 
#define MAX 1000000 // modified to the new size of the array (one million) 
 
// maximum number of threads 
#define NUM_THREADS 4

// Creating an array of one million random numbers
int a[MAX];


int sum[4] = { 0 }; // still dividing the array into 4 subarrays so agian we will still need a space of 4 values in the sum array.
int part = 0;

void *thread_function(void *arg) {

    int thread_id = *(int *)arg;
   
    
     int thread_part = part++; 
    
    for (int i = thread_part * (MAX / 4); i < (thread_part + 1) * (MAX / 4); i++) // no changes required since we are still using 4 threads
        sum[thread_part] += a[i]; 

    printf("Thread %d computed sum of part %d: %d\n", thread_id, thread_part, sum[thread_part]);

    return NULL;
}

int main() {

srand(time(NULL));  // Seed for random number generation

for (int i = 0; i < MAX; i++) {
    a[i] = rand() % 100;  // Random numbers between 0 and 99
}
    pthread_t threads[NUM_THREADS];
    int thread_args[NUM_THREADS];




    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_args[i] = i;
        pthread_create(&threads[i], NULL, thread_function, &thread_args[i]);
    }

    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }
  int total_sum = 0; 
    for (int i = 0; i < NUM_THREADS; i++) 
        total_sum += sum[i]; 
 
 
    printf("in main Total sum: %d\n", total_sum);

    return 0;
}
