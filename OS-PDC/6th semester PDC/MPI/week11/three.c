#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>
int main()
{
    MPI_Init(NULL, NULL);
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    // Each process gets different random numbers
    srand(time(NULL) + rank);
    int a = rand() % 100;
    int b = rand() % 100;
    int local_sum = a + b;
    printf("Process %d: %d + %d = %d\n", rank, a, b, local_sum);
    // Sum all local sums to process 0
    int global_sum;
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0)
    {
        printf("\nTotal sum from all processes: %d\n", global_sum);
    }
    MPI_Finalize();
    return 0;
}