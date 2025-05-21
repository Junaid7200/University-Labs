#include <stdio.h>
#include <mpi.h>
int main()
{
    MPI_Init(NULL, NULL);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int data[12] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120};
    // Only root has this
    int local_data[3]; // Each process will receive 3 elements
    MPI_Scatter(
        data, 3, MPI_INT, // Send 3 ints from root's 'data'
        local_data, 3, MPI_INT, // Each process receives 3 ints into 'local_data'
       
        0, MPI_COMM_WORLD // Root is rank 0
    );
    // Each process prints its received data
    printf("Process %d received: %d, %d, %d\n",
           rank, local_data[0], local_data[1], local_data[2]);
    MPI_Finalize();
    return 0;
}