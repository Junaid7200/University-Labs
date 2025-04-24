#include <stdatomic.h>
#include <pthread.h>
#include <stdio.h>

atomic_int lock = 0; // Atomic variable for CAS-based locking

void* increment(void* arg) {
    int expected = 0;
    // Attempt to acquire the lock using CAS
    while (!atomic_compare_exchange_strong(&lock, &expected, 1)) {
        expected = 0; // Reset expected if CAS fails
    }

    // Critical Section
    printf("Incrementing\n");
    // Simulate work by modifying shared data (if any)
    // ...

    // Release the lock
    lock = 0;
    return NULL;
}

void* decrement(void* arg) {
    int expected = 0;
    // Attempt to acquire the lock using CAS
    while (!atomic_compare_exchange_strong(&lock, &expected, 1)) {
        expected = 0; // Reset expected if CAS fails
    }

    // Critical Section
    printf("Decrementing\n");
    // Simulate work by modifying shared data (if any)
    // ...

    // Release the lock
    lock = 0;
    return NULL;
}

int main() {
    pthread_t t1, t2;

    // Create two threads: one for incrementing and one for decrementing
    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, decrement, NULL);

    // Wait for both threads to finish
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("All operations complete.\n");
    return 0;
}
