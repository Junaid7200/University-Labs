#include <stdio.h>
#include <omp.h>
 
int main() {
    // Set the number of threads
    //omp_set_num_threads(16);
int x=20;

    
    #pragma omp parallel for lastprivate(x)
    for (int i = 0; i < 10; i++)
    {
        
       printf("Thread %d: x (start) = %d  for i=%d\n", omp_get_thread_num(), x,i);
       #pragma omp atomic
        x += 1;  // Each thread modifies its own copy
        printf("Thread %d: x (end) = %d\n", omp_get_thread_num(), x);
    }
printf("after parellel region x=  %d\n", x);
    return 0;
}