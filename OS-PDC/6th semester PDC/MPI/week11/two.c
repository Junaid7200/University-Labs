#include <stdio.h>
#include <mpi.h>
int main()
{
    MPI_Init(NULL, NULL);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int local_data[2] = {rank * 10, rank * 10 + 5}; // Each process has 2 values

    int gathered_data[8]; // Root will collect all data (4 processes × 2 elements)
    // Gather data at root (rank 0)
    MPI_Gather(
        local_data, 2, MPI_INT,    // Each process sends 2 ints
        gathered_data, 2, MPI_INT, // Root receives 2 ints per process
        0, MPI_COMM_WORLD          // Root is rank 0
    );
    // Root prints the gathered data
    if (rank == 0)
    {
        printf("Gathered data at root: ");
        for (int i = 0; i < 8; i++)
        {
            printf("%d ", gathered_data[i]);
        }
        printf("\n");
    }
    MPI_Finalize();
    return 0;
}