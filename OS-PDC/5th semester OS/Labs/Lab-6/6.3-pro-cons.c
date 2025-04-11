//Describe the technical details of the program, focusing on its core functionality.
//Explain the roles of the producer and consumer in the program. 
//      There are two threads in this program, a producer and a consumer thread. The producer generates the data and places it in the buffer global variable, the consumer consumes the buffer data. the buffer itself is a global variable (or a preprocessor directive). 
// if the consumer and producer both enter the critical section simultaneously then that would cause race condition, they would be modifying the shared value at the same time.
//Explain the roles of the producer and consumer in the program. 

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 10

int buffer[BUFFER_SIZE];    // this is the global variable called buffer, it will be used by both the producer and the consumer
int count = 0;  // index count of the buffer array
int producing=30;   // producer uses this variable to add this many new objects to the buffer array
int consuming=30;   // consumer uses this variable to delete (consume) this many object from the buffer array


// below are the producer and consumer thread functions, which will execute simultaneously here and might end up causing race condition since no countermeasure like mutex or semaphore are implemented.
void* producer(void* arg) {

    int item;
    while (producing>0) {
        item = rand() % 100; // Produce an item 0 to 99
        
        // Add the item to the buffer
        buffer[count++] = item;
        printf("Produced: %d\n", item);
        producing--;
        
    }
    return NULL;
}

void* consumer(void* arg) {
    int item;
    while (consuming>0) {
        

        // Remove the item from the buffer
        item = buffer[--count];
        printf("Consumed: %d\n", item);
        consuming--;
       
    }
    return NULL;
}

int main() {
    // creating the producer and consumer threads
    pthread_t prod, cons;

   // starting up both threads and giving them their respective functions
    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);

    // making the parent process wait for both threads to complete execution
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    return 0;
}


// Define what a race condition is in the context of concurrent programming. o 	Identify the specific parts of the code where the race condition occurs. 
// Explain why the race condition happens and how it affects the program’s behavior. 

// A race condition is when multiple threads try to access a shared value at the same time and manipulate that value simultaneously. the race condition occurs on the buffer array in both of the producer and the consumer functions, that buffer array is global and therefore the shared memory where the race condition is taking place