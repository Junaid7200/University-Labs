#include <mpi.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char** argv) {
    int world_rank;
    int world_size;

    // Initialize the MPI environment
    MPI_Init(&argc, &argv);

    // Get the number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    // Get the rank (ID) of this process
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

    // Print out a message from each process
    printf("Hello from process %d of %d\n", world_rank, world_size);

    sleep(10);
    // Finalize the MPI environment
    MPI_Finalize();
    return 0;
}