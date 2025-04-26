#include <pthread.h>
#include <stdio.h>

int shared_variable = 0;
int interrupts_disabled = 0;

void disable_interrupts() { interrupts_disabled = 1; }
void enable_interrupts() { interrupts_disabled = 0; }

void* increment(void* arg) {
    disable_interrupts();
    if (!interrupts_disabled) return NULL; // Simulate interrupt disabling
    shared_variable++;
    printf("Increment: %d\n", shared_variable);
    enable_interrupts();
    return NULL;
}

void* decrement(void* arg) {
    disable_interrupts();
    if (!interrupts_disabled) return NULL;
    shared_variable--;
    printf("Decrement: %d\n", shared_variable);
    enable_interrupts();
    return NULL;
}

int main() {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, decrement, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Final value: %d\n", shared_variable);
    return 0;
}
