//Provide a detailed explanation of the program’s functionality and its technical aspects. 
//  The code file 6.2-sema-sol is code for implementing a binary semaphore, which acts almost completely the same as a mutex lock. Semaphore is another method of implementing mutual exclusion, and hence avoiding the race condition. We have 2 threads in the code, both of which share a global variable, so the race condition can possibly occur. The semaphore is used here to avoid that race condition and get the desired answer






//Highlight the main algorithms or techniques used in the program.
//  ▪	Here is a breakdown of the algorithm and the techniques used:
//  •	We start off by creating a global semaphore object.
//  •	We initialize the semaphore object in the main function.
//  •	We then use the two methods of the semaphore object in process0 and process1 function. The semaphore has 2 main functions:
//  o	Semwait: this is used to decrement the semaphore object; the thread basically takes the semaphore (represented through the decrement) and goes into the critical section. If the value of the semaphore object is already 0, then the semwait function blocks the thread and doesn’t let it take (decrement) the semaphore object
//  o	SemPost: This is used to increment the semaphore object; the thread is basically giving/releasing (incrementing) a semaphore which the other thread can use to enter the critical section (using semwait). Basically, it puts another process in the ready queue.
//  •	We use semwait in the entry section of the critical section and we use sempost in the exit section.
//  •	Finally, we have the destruction of the semaphore object as usual, just like we did with the mutex object.



#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_ITERATIONS 10000    // the number of times we want each thread to execute its critical section

int count = 10;
sem_t semaphore; // semaphore object, its a global object since it will be used across the program

// Critical section function
void critical_section(int process) {
    if(process==0){

        for (int i = 0; i < NUM_ITERATIONS; i++)
        count--;
    }
    else
    {
        for (int i = 0; i < NUM_ITERATIONS; i++)
        count++;
    }
}

// Function for process 0
void *process0(void *arg) {
    // this is the entry section where we call sem_wait to either block or take (decrement) a semaphore and go into the critical section, if semaphore is already 0, then semwait blocks the thread, if its more, then it lets the thread enter the critical section.
        sem_wait(&semaphore); // Wait (decrement semaphore)
        critical_section(0);
    // this is the exit section where we increment (release) the semaphore so another thread can use it, essentially putting that process in the ready queue. the same process happens in process1
        sem_post(&semaphore); // Signal (increment semaphore)
    
    return NULL;
}

// Function for process 1
void *process1(void *arg) {
    
        sem_wait(&semaphore); // Wait (decrement semaphore)
        critical_section(1);
        sem_post(&semaphore); // Signal (increment semaphore)
    
    return NULL;
}

int main() {

    struct timespec start, end;
    double elapsed_timep, elapsed_timet;

    clock_gettime(CLOCK_MONOTONIC, &start);
    pthread_t thread0, thread1;

    // Initialize semaphore: we will first be initializing the semaphore object with a value, the first arg is an address of the global variable we created above, the second arg is set to 0, it is the scope of the semaphore, it means that the semaphore is shared between threads of the same processes, a non zero value would make it accessible across multiple processes. the third arg is set to 1, it is the initial value of the semaphore that it starts with
    sem_init(&semaphore, 0, 1);

    // Create threads
    pthread_create(&thread0, NULL, process0, NULL);
    pthread_create(&thread1, NULL, process1, NULL);

    // Wait for threads to finish
    pthread_join(thread0, NULL);
    pthread_join(thread1, NULL);

    // Destroy semaphore: just like in mutex, after we are done using the semaphore object, we will destroy it
    sem_destroy(&semaphore);


    clock_gettime(CLOCK_MONOTONIC, &end);
    elapsed_timep = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Time taken for execution of the entire program is: %f\n", elapsed_timep);
    printf("Final count: %d\n", count);

    return 0;
}



//  ▪	AVERAGE of 10 executions: 0.0004286


//  Analyze the results and discuss any observed patterns or anomalies. 
//  ▪	The OS schedules threads differently each time the program runs, affecting how long each thread waits for access.
//  ▪	Semaphores manage access but still depend on the timing of wait and signal calls, potentially causing slight delays if threads try to access resources simultaneously.
//  ▪	Variations in CPU and memory load from other processes impact thread execution times, especially with competing background processes.
