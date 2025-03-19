#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Program has started!\n");
    for (int i = 1; i <= 5; ++i) {
        printf("Iteration %d\n", i);
        sleep(1); // Sleep for 1 second
    }
    printf("Program is ending!\n");
    return 0;
}
