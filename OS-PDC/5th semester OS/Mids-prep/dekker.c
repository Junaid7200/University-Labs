#include <pthread.h>
#include <stdio.h>
#include <stdbool.h>

int shared_variable = 0;
bool flag[2] = {false, false};  // Flags indicating intent to enter critical section
int turn = 0;                   // Tracks whose turn it is to enter

void* increment(void* arg) {
    flag[0] = true;               // Process 0 wants to enter
    while (flag[1]) {             // Wait if Process 1 wants to enter
        if (turn == 1) {          // If it's Process 1's turn
            flag[0] = false;      // Back off, allow Process 1 to proceed
            while (turn == 1);    // Busy-wait until turn changes to 0
            flag[0] = true;       // Reassert intent to enter
        }
    }
    // Critical Section
    shared_variable++;
    printf("Increment: %d\n", shared_variable);

    turn = 1;                     // Give turn to Process 1
    flag[0] = false;              // Exit critical section
    return NULL;
}

void* decrement(void* arg) {
    flag[1] = true;               // Process 1 wants to enter
    while (flag[0]) {             // Wait if Process 0 wants to enter
        if (turn == 0) {          // If it's Process 0's turn
            flag[1] = false;      // Back off, allow Process 0 to proceed
            while (turn == 0);    // Busy-wait until turn changes to 1
            flag[1] = true;       // Reassert intent to enter
        }
    }
    // Critical Section
    shared_variable--;
    printf("Decrement: %d\n", shared_variable);

    turn = 0;                     // Give turn to Process 0
    flag[1] = false;              // Exit critical section
    return NULL;
}

int main() {
    pthread_t t1, t2;

    // Create two threads: one for incrementing and one for decrementing
    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, decrement, NULL);

    // Wait for both threads to complete
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    // Print the final value of shared_variable
    printf("Final value: %d\n", shared_variable);
    return 0;
}
