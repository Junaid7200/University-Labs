// file: mpi_send_recv_two_way.c
#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    const int tag = 0;
    int send_value, recv_value;

    if (rank == 0) {
        send_value = 123;
        // 0 sends first, then receives
        MPI_Send(&send_value, 1, MPI_INT, 1, tag, MPI_COMM_WORLD);
        printf("Process 0 sent %d to process 1\n", send_value);

        MPI_Recv(&recv_value, 1, MPI_INT, 1, tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Process 0 received %d from process 1\n", recv_value);
    }
    else if (rank == 1) {
        send_value = 456;
        // 1 receives first, then sends
        MPI_Recv(&recv_value, 1, MPI_INT, 0, tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Process 1 received %d from process 0\n", recv_value);

        MPI_Send(&send_value, 1, MPI_INT, 0, tag, MPI_COMM_WORLD);
        printf("Process 1 sent %d to process 0\n", send_value);
    }

    MPI_Finalize();
    return 0;
}
