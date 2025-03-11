// WHAT IF WE USED ONE THREAD ONLY
#include <stdio.h>
#include <pthread.h>

// size of array 
#define MAX 16 
 
// maximum number of threads 

#define NUM_THREADS 1

int a[] = { 1, 5, 7, 10, 12, 14, 15, 18, 20, 22, 25, 27, 30, 64, 110, 220 }; 
    //int sum[MAX] = { 0 }; // won't need to use this
    //int part = 0;         // there will be no partitions so no need to use this either
    int total_sum = 0;

void *thread_function(void *arg) {
    int thread_id = *(int *)arg;
   
    
     //int thread_part = part++; // this will not be used either
 
    // for (int i = thread_part * (MAX / 4); i < (thread_part + 1) * (MAX / 4); i++)  // this for loop was used to partitioning the array but we aren't partitioning here so don't need this loop
        //sum[thread_part] += a[i]; 

    for (int i = 0; i < MAX; i++) {
        total_sum += a[i];
    }
    printf("Thread %d computed sum of part (there is only one part so it calculated the entire array) %d\n", thread_id, total_sum);

    return NULL;
}

int main() {
    pthread_t thread;
    int thread_arg;

        pthread_create(&thread, NULL, thread_function, &thread_arg);

        pthread_join(thread, NULL);

    // int total_sum = 0;    // this loop will be dismissed since the sum is already calculated by the single thread in its function
    // for (int i = 0; i < NUM_THREADS; i++) 
    // total_sum += sum[i]; 

 
    printf("in main Total sum is: %d\n", total_sum);

    return 0;
}

/*
1: what is the working of the code of line20 to line25( partition of the array for different threds)
2: what is the working of the code of line44 to line49 ( integrations of different individual threads sum into overall sum)
3: what are the effects and modification for the different no of threads, 1,2,8 as line no10
4: modify the array for 1000000 elements,with random numbers, do all changes in the code for new array sum

3:
*/