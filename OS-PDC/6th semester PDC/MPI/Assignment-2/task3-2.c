#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int ROWS = 3, COLS = 4;
    double matrix[ROWS][COLS];

    // Root process initializes the matrix
    if (rank == 0) {
        printf("Root initializing matrix:\n");
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                matrix[i][j] = i * 10 + j;
                printf("%.1f ", matrix[i][j]);
            }
            printf("\n");
        }
    }

    // Start measuring time for the broadcast operation
    double start_time = MPI_Wtime();

    // Broadcast the entire matrix to all processes
    MPI_Bcast(matrix, ROWS * COLS, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // End measuring time for the broadcast operation
    double end_time = MPI_Wtime();
    double elapsed_time = end_time - start_time;

    // Print the execution time of the broadcast operation
    if (rank == 0) {
        printf("Time taken for MPI_Bcast: %f seconds\n", elapsed_time);
    }

    // Synchronize processes before displaying the result
    MPI_Barrier(MPI_COMM_WORLD);

    // Print the received matrix for each process
    for (int p = 0; p < size; p++) {
        if (rank == p) {
            printf("Process %d received:\n", rank);
            for (int i = 0; i < ROWS; i++) {
                for (int j = 0; j < COLS; j++) {
                    printf("%.1f ", matrix[i][j]);
                }
                printf("\n");
            }
            fflush(stdout);
        }
        MPI_Barrier(MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
