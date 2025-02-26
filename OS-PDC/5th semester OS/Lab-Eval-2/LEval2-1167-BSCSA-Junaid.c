// name: Syed Junaid Jaffery                                                                Reg: 22-NTU-CS-1167

//includes
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdlib.h>


 
pthread_mutex_t mutex;

#define SIZE 1000000

#define NUM_THREADS 8

 

int array1[SIZE];

int array2[SIZE];

// so there was the result array, it had the array size set to a million, we don't need that, we have 8 arrays, they will compute 8 sums of 8 sub-arrays, so we don't need more then 8 slots in our array
int result[8] = {0,0,0,0,0,0,0,0};

// to move the array properly
 int part = 0;

 

void* add_arrays(void* arg) {
// I am going to be using a static variable where there could be a race condition so going to use mutex lock for mutual exclusion
pthread_mutex_lock(&mutex);

int thread_part = part++;   // thread_part would be 1 less then part, since ++ is in the suffix

//printf("%d\n", thread_part);      // ignore this, just a print statement used for debugging

int sum = 0;    // each sub array sum is going to be here 
static int thread_count = 0;
//printf("%d\n", thread_part);      // again ignore, another print statement used for debugging

for (int i = thread_part * (SIZE/8); i < (thread_part + 1) * (SIZE/8); i++) {   // the loop needs to iterate in such a way that we get 8 total sub-arrays, which is why that formula is being used

    //printf("%d : %d\n", array1[i], array2[i]);        // more debugging print statements

        result[thread_count] += array1[i] + array2[i];  // summing both SUB-arrays into 1 value and storing it in the result array (result array will have a total of 8 sums)
        //printf("%d\n", thread_count);                 // just another statement for debugging 
}
        //printf("%d\n", result[thread_count]); // just another statement for debugging

thread_count++; // increment that static variable that will be shared accross all thread to easily store the result of each subarray in the right index
sum = 0;

pthread_mutex_unlock(&mutex);   // now we unlock in order to let the next thread enter our critical section

// NOTE: I'm well aware that the critical section is not the entire fucntion, its just that thread_count variable that might have a race condition on it, but having mutex over the entire thing or on that only would have negligible difference (you can check both execution times if you wanna)


    return NULL;
}

 



int main() {
    // initiate that mutex object that we had globally created above
    pthread_mutex_init(&mutex,NULL);

    pthread_t threads[NUM_THREADS]; // as provided

    // Initialize arrays with random values

    srand(time(NULL));  // as provided

    for (int i = 0; i < SIZE; i++) {    // as provided (we are just adding random values to both array, a million random value to be exact)

        array1[i] = rand() % 100;

        array2[i] = rand() % 100;

    }

    // CALCULATING COMPLETE EXECUTION TIME OF THE WHOLE PROGRAM (not just multithread part as the question doesn't specify) USING CLOCK method

    clock_t starting = clock();

    // Create threads

    for (int i = 0; i < NUM_THREADS; i++) { // calling pthread_create for all 8 threads and passing the same function for each

        pthread_create(&threads[i], NULL, add_arrays, NULL);

    }

    // Wait for threads to finish

    for (int i = 0; i < NUM_THREADS; i++) { // pthread_join to make the main process wait for the thread execution to complete

        pthread_join(threads[i], NULL);

    }

 

    //Print the result
    int bigSum = 0; // we got our 8 results from the 8 threads in our result array, now we can simply sum up that array. the bigSum variable stores the massive sum of both arrays combined

    //printf("Result array :\n");
    for (int i = 0; i < 8; i++) {
        //printf("%d\n", result[i]);
        bigSum += result[i];
    }

    printf("Total result of the sum of both arrays using eight threads: %d\n", bigSum); // just priting the sum, nothing interesting

 // destroy that mutex object we created
 pthread_mutex_destroy(&mutex);


clock_t ending = clock();
double total_time = (double)(ending - starting)/ CLOCKS_PER_SEC;

printf("Total time taken for the whole program to execute is: %f\n", total_time);

    return 0;

}

 



/*

Questions

1-      Convert and Complete the code of addition of both arrays with proper portioning of array for 8 threads  DONE

2-      Insert proper comments for important part of code                                                       DONE

3-      Calculate the average execution time for at least 5-time execution of the solution code                 DONE

4-      Write concluding remarks                                                                                DONE
*/



/*

Answer


1 - We were given 2 arrays, each having a million elements, we had to use 8 threads to add them both up and provide a complete sum. 8 threads means that the 2 big arrays would basically have to be partitioned into 8 equal parts. like as follows:
biArray1 = s1,s2,s3,s4,s5,s6,s7,s8              s means subarrays of first bigArray
biArray2 = bs1,bs2,bs3,bs4,bs5,bs6,bs7,bs8      bs means subarrays of second bigArray

sum1 = s1 + bs1
sum2 = s2 + bs2
sum3 = s3 + bs3
sum4 = s4 + bs4
sum5 = s5 + bs5
sum6 = s6 + bs6
sum7 = s7 + bs7
sum8 = s8 + bs8

total_Sum = sum1 + sum2 + sum3 + sum4 + sum5 + sum6 + sum7 + sum 8



that is basically the entire process summarized



2 - comment added above

3 - EXECUTION AVERAGE OF 5 TOTAL EXECUTIONS: 0.0014934 (used clock_t instead of clock_gettime since clock_t has less code and does the exact same thing essentially)



4 - Concluding Remarks: Its better to provide students flexibility from the start of the evaluation instead of providing them some code and then providing flexibility as well. Overall, it was a bit confusing but I tried to give the solution that seemed most appropriate to me, I tried using kinda unnecessary stuff (like static variable and mutex lock) and it probably can be done without it as well, but it seemed like the best appraoch in context of what we have studied so far. 
Here are the key takeaways:
    - Both array were successfully divided into 8 equal parts for our 4 threads (you can check by commenting out the prinft statements)
    - The sums of these subarrays were successfully stored in the result array (8 slots occupied for 8 sums)
    - The result array was then summed up to get the total sum in the main.
    - The execution time of the entire program was  calculated using clock()
    - The program was executed 5 times and then the average of that was given above
    - The code was commented out well (as well as can be in the time provided I suppose)


*/