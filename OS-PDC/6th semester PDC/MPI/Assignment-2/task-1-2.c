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

    // Root process will send a message to at least 4 other processors
    if (world_rank == 0) {
        // Message to be sent
        char message[] = "Hello from root process!";
        double start_time, end_time, elapsed_time;
        
        // Measure time for communication
        start_time = MPI_Wtime();

        // Send the message to 4 other processes (processors 1 to 4)
        for (int i = 1; i <= 4; i++) {
            MPI_Send(message, sizeof(message), MPI_CHAR, i, 0, MPI_COMM_WORLD);
        }

        end_time = MPI_Wtime();
        elapsed_time = end_time - start_time;
        printf("Root process sent message to 4 processes in %f seconds\n", elapsed_time);
    }
    // Other processes (1 to 4) will receive the message and process it
    else if (world_rank <= 4) {
        char received_message[100];
        
        // Receive the message from the root process
        MPI_Recv(received_message, sizeof(received_message), MPI_CHAR, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
        // Process the message (example: just print it)
        printf("Process %d received message: %s\n", world_rank, received_message);
    }

    // Finalize the MPI environment
    MPI_Finalize();
    return 0;
}
