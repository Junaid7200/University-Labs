#include <stdio.h> 

#include <omp.h> 

 

int main() { 

    // Enable parallel execution 

    #pragma omp parallel 

    { 

        printf("Hello, World! from thread %d\n", omp_get_thread_num()); 

    } 

    return 0; 

} 