// 1,000,000 random values in an array being added up using 4 threads (time calculation using clock; Question 4 part 1)
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>  // this library give us the functiosn: rand() and srand()
#include <time.h>    // this library gives us the functions: time() seed

// size of array 
#define MAX 1000000 // modified to the new size of the array (one million) 
 
// maximum number of threads 
#define NUM_THREADS 4

// Creating an array of one million random numbers
int a[MAX];


int sum[4] = { 0 }; // still dividing the array into 4 subarrays so agian we will still need a space of 4 values in the sum array.
double time_sum[4] = { 0 };
int part = 0;

void *thread_function(void *arg) {

    clock_t starting_time_thread = clock();
    int thread_id = *(int *)arg;
   
    
     int thread_part = part++; 
    
    for (int i = thread_part * (MAX / 4); i < (thread_part + 1) * (MAX / 4); i++) // no changes required since we are still using 4 threads
        sum[thread_part] += a[i]; 

    printf("Thread %d computed sum of part %d: %d\n", thread_id, thread_part, sum[thread_part]);

    clock_t ending_time_thread = clock();

    double thread_time = (double)(ending_time_thread - starting_time_thread) /CLOCKS_PER_SEC;

    printf("Thread %d took %f seconds to execute\n", thread_id, thread_time);
    time_sum[thread_part] = thread_time;
    return NULL;
}

int main() {

srand(time(NULL));  // Seed for random number generation

for (int i = 0; i < MAX; i++) {
    a[i] = rand() % 100;  // Random numbers between 0 and 99
}
    pthread_t threads[NUM_THREADS];
    int thread_args[NUM_THREADS];


// this is where the thread execution starts, so we should calculate the time from here to the termination of the threads
clock_t starting = clock();

    for (int i = 0; i < NUM_THREADS; ++i) {
        thread_args[i] = i;
        pthread_create(&threads[i], NULL, thread_function, &thread_args[i]);
    }

    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }
//   int total_sum = 0; 
//     for (int i = 0; i < NUM_THREADS; i++) 
//         total_sum += sum[i]; 


 
// this is where the entire thing ends and we get the final result of our calculations so we can get the time here and then subtract from start time
clock_t ending = clock();

double total_time = (double)(ending - starting) / CLOCKS_PER_SEC;
 

   double total_thread_time = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_thread_time += time_sum[i];
 }
    //printf("in main Total sum: %d\n", total_sum);
    printf("Total execution time that all 4 threads took: %f\n", total_thread_time);
    printf("Total time taken to execute the entire multi-threading part from thread creation to getting the total sum: %f seconds\n", total_time);

    return 0;
}
