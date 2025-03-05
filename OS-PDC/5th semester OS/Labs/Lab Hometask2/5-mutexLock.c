#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#define NUM_ITERATIONS 100000

// don't need any flags or turn variables, just need a mutex object
pthread_mutex_t lock; 
// Shared variables
int count=0;



// Critical section function
void *critical_section(void *process) {
    int process_int = *(int *)process;

    //printf("Process %d is in the critical section\n", process);
    //sleep(1); // Simulate some work in the critical section

    pthread_mutex_lock(&lock); // we lock the critical section as soon as a process enters it

    if(process_int==0){
        
        for (int i = 0; i < NUM_ITERATIONS; i++)    // difference No. 1
            count--;
    }
    else
    {
        for (int i = 0; i < NUM_ITERATIONS; i++)
            count++;
    
    }

   // printf("Process %d has updated count to %d\n", process, count);
    //printf("Process %d is leaving the critical section\n", process);
    pthread_mutex_unlock(&lock);   // we unlcok the critical section as soon as the process is about to exit it
    return NULL;
}


int main() {
    pthread_t thread0, thread1;

    pthread_mutex_init(&lock, NULL);    // this is just the initialization of the mutex object

    // Create threads
    int thread0_num = 0;
    int thread1_num = 1;
    pthread_create(&thread0, NULL, critical_section, &thread0_num);
    pthread_create(&thread1, NULL, critical_section, &thread1_num);

    // Wait for threads to finish
    pthread_join(thread0, NULL);
    pthread_join(thread1, NULL);


    pthread_mutex_destroy(&lock);   // we destroy our mutex object after we are done using it

    printf("Final count: %d\n", count);

    return 0;
}