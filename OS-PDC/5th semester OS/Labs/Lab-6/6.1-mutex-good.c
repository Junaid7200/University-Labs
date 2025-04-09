//Explain the purpose and functionality of the program.
//  The code file 6.1-mutex-good is an implementation of the mutex algorithm that is used as a solution for the race condition and implements mutual exclusion into the program. 
//  so the threads are managed properly. The main function it performs is the proper management of the shared memory that both threads manipulate (the global variable count).
//  Assuming that the algorithm is implemented correctly, we should get the predicted result (the count should stay 10 after both threads have completed execution).

//Describe the main components and their roles in the program. 
//  The below code is an implementation of the mutex algorithm; this algorithm involves the following steps:
//    1. we make a global pthread_mutex_t object
//    2. we initialize that mutex object in the main function.
//    3. we then lock and unlock the mutex object before (entry section) and after (exit section) the critical section in both thread functions (process0 and process1) 
//    4. Finally, after we have used pthread_join and the threads have completed their work, we destroy the mutex object


#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#define NUM_ITERATIONS 1000000

int count=10;

pthread_mutex_t mutex; // mutex object

// Critical section function
void critical_section(int process) {
    //printf("Process %d is in the critical section\n", process);
    //sleep(1); // Simulate some work in the critical section
    if(process==0){

        for (int i = 0; i < NUM_ITERATIONS; i++)
        count--;
    }
    else
    {
        for (int i = 0; i < NUM_ITERATIONS; i++)
        count++;
    }
    //printf("Process %d has updated count to %d\n", process, count);
    //printf("Process %d is leaving the critical section\n", process);
}

// Peterson's Algorithm function for process 0
void *process0(void *arg) {
           
        pthread_mutex_lock(&mutex); // lock

        // Critical section
        critical_section(0);
        // Exit section
        
        pthread_mutex_unlock(&mutex); // unlock
    
    return NULL;
}

// Peterson's Algorithm function for process 1
void *process1(void *arg) {
    
        // locking the critical section so the other process can't use it and cause race condition
        pthread_mutex_lock(&mutex); // lock

        // Critical section
        critical_section(1);
        // Exit section
        
        // unlocking the critical section so the other process can use the critical secions (same locking and unlocking mechanism is being used  in process0 functions)
        pthread_mutex_unlock(&mutex); // unlock
       
    
    return NULL;
}

int main() {
    
    struct timespec start, end;
    double elapsed_timep, elapsed_timet;

    clock_gettime(CLOCK_MONOTONIC, &start);

    pthread_t thread0, thread1, thread2, thread3;

    // we made a global mutex object at the top, now here, we are initializing that global object here
    pthread_mutex_init(&mutex,NULL); // initialize mutex

    // Create threads
    pthread_create(&thread0, NULL, process0, NULL);
    pthread_create(&thread1, NULL, process1, NULL);
    pthread_create(&thread2, NULL, process0, NULL);
    pthread_create(&thread3, NULL, process1, NULL);

    // Wait for threads to finish execution
    pthread_join(thread0, NULL);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);
    
    // we used the mutex object in the threads and now its work is complete so time to destroy it
    pthread_mutex_destroy(&mutex); // destroy mutex


    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed_timep = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Time taken for execution of the entire program is: %f\n", elapsed_timep);
    printf("Final count: %d\n", count);

    return 0;
}

/*
The above code is implementaion of the mutex algorithm, this algorithm involves the following steps:
    1. we make a global pthread_mutex_t object
    2. we initialize that mutex object in the main function.
    3. we then lock and unlock the mutex object before (entry section) and after (exit section) the critical section in both thread functions (process0 and process1) 
    4. finally, after we have used pthread_join and the threads have completed their work, we destroy the mutex object
*/



// Run the program at least 10 times and compute the average execution time. o 
// ▪	AVERAGE of 10 executions (from initialization to after the destruction of mutex): 0.001454
// Discuss any variations in the execution time and possible reasons for these variations. 
// ▪	There are several reasons why the time varies each time; each respective execution of the program happens at a different time, so the background processes happening at that particular time would be different, which results in the processor sometimes executing the proce
// ss quicker than other times.
// ▪	One more possible reason is that the locking of the threads might happen a lot more in one iteration of the whole program than in other iterations; more locking would result in slight differences in the entire execution time.
// ▪	The starting order of the threads might also be different, which leads to differences in how the OS interacts with the threads. Additionally, cache efficiency also varies between runtime, and the delay in memory access also causes some slight differences in the execution times.
// 
