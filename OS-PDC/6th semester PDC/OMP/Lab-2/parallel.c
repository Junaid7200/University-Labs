#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

// argc is the number of args in the cmd, the first arg is argc which is the number of arguments passed in cmd, the first arg is literally the name of the code file btw. 
// argv are the actual arguments
int main(int argc, char *argv[]) {
    // Convert argument to integer
    int num_threads = atoi(argv[1]);

    omp_set_num_threads(num_threads);

    #pragma omp parallel
    {

        int thread_id = omp_get_thread_num();
        printf("Hello, World from thread %d\n", thread_id);
    }

    return 0;
}
