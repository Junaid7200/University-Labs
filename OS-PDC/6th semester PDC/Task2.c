// file: mpi_bcast_manual_timed_root.c
#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 5) {
        if (rank == 0)
            fprintf(stderr, "Error: this program requires at least 5 processes\n");
        MPI_Finalize();
        return 1;
    }

    const int tag = 0;
    int message = 42;
    int processed;
    double t_start, t_end;

    // 1) synchronize all before timing
    MPI_Barrier(MPI_COMM_WORLD);

    // 2) root sends, others receive & process
    if (rank == 0) {
        t_start = MPI_Wtime();
        for (int dst = 1; dst <= 4; ++dst) {
            MPI_Send(&message, 1, MPI_INT, dst, tag, MPI_COMM_WORLD);
        }
    } else if (rank <= 4) {
        MPI_Recv(&message, 1, MPI_INT, 0, tag, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        processed = message * rank;
        printf("Rank %d processed message = %d\n", rank, processed);
    }

    // 3) wait for everyone to finish
    MPI_Barrier(MPI_COMM_WORLD);
    if (rank == 0) {
        t_end = MPI_Wtime();
        printf("Total communication time (rank 0) = %f seconds\n", t_end - t_start);
    }

    MPI_Finalize();
    return 0;
}
