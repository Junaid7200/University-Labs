#include <stdio.h>
#include <omp.h>
 
int main() {
    // Set the number of threads
    //omp_set_num_threads(16);
   
   
int x=20;
 
    #pragma omp parallel for firstprivate(x)
    for (int i = 1; i < 5; i++) {
       printf("Thread %d: x (stat) = %d  for i=%d\n", omp_get_thread_num(), x,i);
        x += i;  // Each thread modifies its own copy
        printf("Thread %d: x (end) = %d\n", omp_get_thread_num(), x);
       
    }
printf("after parellel region x=  %d\n", x);
    return 0;
}