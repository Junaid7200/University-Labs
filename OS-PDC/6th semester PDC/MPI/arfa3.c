#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

#define ARRAY_SIZE 1000000 // Size of message buffer

int main(int argc, char *argv[]) {
    int rank, size;
    int *send_buffer, *recv_buffer;
    MPI_Request send_request, recv_request;
    MPI_Status send_status, recv_status;
    double start_time, end_time;
    
    // Initialize MPI
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    if (size < 2) {
        printf("This program requires at least 2 processes\n");
        MPI_Finalize();
        return 1;
    }
    
    // Allocate memory for buffers
    send_buffer = (int *)malloc(ARRAY_SIZE * sizeof(int));
    recv_buffer = (int *)malloc(ARRAY_SIZE * sizeof(int));
    
    // Initialize send buffer with rank-specific data
    for (int i = 0; i < ARRAY_SIZE; i++) {
        send_buffer[i] = rank * 1000 + i;
    }
    
    // Calculate neighbor ranks
    int next = (rank + 1) % size;
    int prev = (rank - 1 + size) % size;
    
    // Synchronize before starting timing
    MPI_Barrier(MPI_COMM_WORLD);
    start_time = MPI_Wtime();
    
    // Non-blocking send and receive
    // This approach is deadlock-free because send and receive operations start simultaneously
    MPI_Isend(send_buffer, ARRAY_SIZE, MPI_INT, next, 0, MPI_COMM_WORLD, &send_request);
    MPI_Irecv(recv_buffer, ARRAY_SIZE, MPI_INT, prev, 0, MPI_COMM_WORLD, &recv_request);
    
    // Do some additional work here if needed
    // This represents the advantage of non-blocking operations - can do other work while communication happens
    
    // Wait for both operations to complete
    MPI_Wait(&send_request, &send_status);
    MPI_Wait(&recv_request, &recv_status);
    
    end_time = MPI_Wtime();
    
    // Verify received data
    int expected_source = prev * 1000;
    int errors = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (recv_buffer[i] != expected_source + i) {
            errors++;
        }
    }
    
    printf("Process %d: Ring communication complete with %d errors. Time: %f seconds\n", 
           rank, errors, end_time - start_time);
    
    // Calculate and print average time across all processes
    double local_time = end_time - start_time;
    double avg_time;
    MPI_Reduce(&local_time, &avg_time, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    
    if (rank == 0) {
        avg_time /= size;
        printf("Average time for non-blocking communication: %f seconds\n", avg_time);
    }
    
    // Clean up
    free(send_buffer);
    free(recv_buffer);
    MPI_Finalize();
    
    return 0;
}