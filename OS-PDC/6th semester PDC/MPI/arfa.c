#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>

#define BOUNDARY_VALUE 100.0  // Temperature at boundaries

// Function to initialize the grid with boundary conditions
void initialize_grid(double **grid, int N, int start_row, int num_rows) {
    // Initialize interior cells to 0
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0.0;
        }
    }

    // Set top boundary (only for process owning the first row)
    if (start_row == 0) {
        for (int j = 0; j < N; j++) {
            grid[0][j] = BOUNDARY_VALUE;
        }
    }

    // Set bottom boundary (only for process owning the last row)
    if (start_row + num_rows - 1 == N - 1) {
        for (int j = 0; j < N; j++) {
            grid[num_rows-1][j] = BOUNDARY_VALUE;
        }
    }

    // Set left and right boundaries (for all processes)
    for (int i = 0; i < num_rows; i++) {
        // Left boundary
        grid[i][0] = BOUNDARY_VALUE;
        // Right boundary
        grid[i][N-1] = BOUNDARY_VALUE;
    }
}

// Function to allocate a 2D array
double** allocate_2d_array(int rows, int cols) {
    double **arr = (double**)malloc(rows * sizeof(double*));
    for (int i = 0; i < rows; i++) {
        arr[i] = (double*)malloc(cols * sizeof(double));
    }
    return arr;
}

// Function to free a 2D array
void free_2d_array(double **arr, int rows) {
    for (int i = 0; i < rows; i++) {
        free(arr[i]);
    }
    free(arr);
}

// Function to print the grid (for debugging or visualization)
void print_grid(double **grid, int N, int start_row, int num_rows) {
    // Gather the complete grid at rank 0
    MPI_Barrier(MPI_COMM_WORLD);
    
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    if (rank == 0) {
        printf("Final Temperature Grid:\n");
        
        // Print the local part first
        for (int i = 0; i < num_rows; i++) {
            for (int j = 0; j < N; j++) {
                printf("%6.2f ", grid[i][j]);
            }
            printf("\n");
        }
        
        // Receive and print parts from other processes
        for (int src = 1; src < size; src++) {
            int src_start_row, src_num_rows;
            
            // Calculate the number of rows for the source process
            src_start_row = (N * src) / size;
            src_num_rows = (N * (src + 1)) / size - src_start_row;
            
            double **temp_grid = allocate_2d_array(src_num_rows, N);
            
            // Receive each row from the source process
            for (int i = 0; i < src_num_rows; i++) {
                MPI_Recv(temp_grid[i], N, MPI_DOUBLE, src, i, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            }
            
            // Print received rows
            for (int i = 0; i < src_num_rows; i++) {
                for (int j = 0; j < N; j++) {
                    printf("%6.2f ", temp_grid[i][j]);
                }
                printf("\n");
            }
            
            free_2d_array(temp_grid, src_num_rows);
        }
    } else {
        // Send each row to process 0
        for (int i = 0; i < num_rows; i++) {
            MPI_Send(grid[i], N, MPI_DOUBLE, 0, i, MPI_COMM_WORLD);
        }
    }
}

int main(int argc, char *argv[]) {
    int N = 100;             // Default grid size
    double epsilon = 0.001;  // Convergence threshold
    int max_iterations = 10000; // Maximum allowed iterations
    
    // Initialize MPI
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    // Parse command line arguments
    if (argc > 1) {
        N = atoi(argv[1]);
    }

    if (argc > 2) {
        epsilon = atof(argv[2]);
    }
    
    // Check if N is too small
    if (N < size) {
        if (rank == 0) {
            printf("Error: Grid size N must be at least equal to the number of processes\n");
        }
        MPI_Finalize();
        return 1;
    }
    
    // Calculate local grid dimensions
    int start_row = (N * rank) / size;
    int end_row = (N * (rank + 1)) / size - 1;
    int num_rows = end_row - start_row + 1;
    
    // Allocate memory for local grid and temp grid (including ghost rows)
    int local_rows = num_rows + 2; // +2 for ghost rows
    double **grid = allocate_2d_array(local_rows, N);
    double **new_grid = allocate_2d_array(local_rows, N);
    
    // Initialize local grid
    initialize_grid(grid, N, start_row, num_rows);
    
    // Determine neighbors
    int up_rank = (rank == 0) ? MPI_PROC_NULL : rank - 1;
    int down_rank = (rank == size - 1) ? MPI_PROC_NULL : rank + 1;
    
    // Buffers for ghost rows
    double *send_up = (double*)malloc(N * sizeof(double));
    double *send_down = (double*)malloc(N * sizeof(double));
    double *recv_up = (double*)malloc(N * sizeof(double));
    double *recv_down = (double*)malloc(N * sizeof(double));
    
    // Jacobi iteration
    int iteration = 0;
    double global_diff, local_diff;
    MPI_Request requests[4];
    MPI_Status statuses[4];
    
    do {
        // Exchange ghost rows
        // Copy data to send buffers
        if (up_rank != MPI_PROC_NULL) {
            for (int j = 0; j < N; j++) {
                send_up[j] = grid[1][j]; // First real row
            }
        }
        
        if (down_rank != MPI_PROC_NULL) {
            for (int j = 0; j < N; j++) {
                send_down[j] = grid[num_rows][j]; // Last real row
            }
        }
        
        // Non-blocking sends and receives for ghost rows
        MPI_Isend(send_up, N, MPI_DOUBLE, up_rank, 0, MPI_COMM_WORLD, &requests[0]);
        MPI_Isend(send_down, N, MPI_DOUBLE, down_rank, 1, MPI_COMM_WORLD, &requests[1]);
        MPI_Irecv(recv_up, N, MPI_DOUBLE, up_rank, 1, MPI_COMM_WORLD, &requests[2]);
        MPI_Irecv(recv_down, N, MPI_DOUBLE, down_rank, 0, MPI_COMM_WORLD, &requests[3]);
        
        // Wait for all communications to complete
        MPI_Waitall(4, requests, statuses);
        
        // Copy received data to ghost rows
        if (up_rank != MPI_PROC_NULL) {
            for (int j = 0; j < N; j++) {
                grid[0][j] = recv_up[j];
            }
        }
        
        if (down_rank != MPI_PROC_NULL) {
            for (int j = 0; j < N; j++) {
                grid[num_rows+1][j] = recv_down[j];
            }
        }
        
        // Apply Jacobi iteration to interior points
        local_diff = 0.0;
        for (int i = 1; i <= num_rows; i++) {
            for (int j = 1; j < N-1; j++) {
                // Skip boundary points
                if ((start_row + i - 1 == 0) || (start_row + i - 1 == N-1) || (j == 0) || (j == N-1)) {
                    new_grid[i][j] = grid[i][j];
                    continue;
                }
                
                // Update interior points using Jacobi method
                new_grid[i][j] = 0.25 * (grid[i-1][j] + grid[i+1][j] + grid[i][j-1] + grid[i][j+1]);
                
                // Track maximum change
                double diff = fabs(new_grid[i][j] - grid[i][j]);
                if (diff > local_diff) {
                    local_diff = diff;
                }
            }
        }
        
        // Copy new values to grid
        for (int i = 1; i <= num_rows; i++) {
            for (int j = 0; j < N; j++) {
                grid[i][j] = new_grid[i][j];
            }
        }
        
        // Check for global convergence
        MPI_Allreduce(&local_diff, &global_diff, 1, MPI_DOUBLE, MPI_MAX, MPI_COMM_WORLD);
        
        iteration++;
        
        // Optional periodic output from rank 0
        if (rank == 0 && iteration % 100 == 0) {
            printf("Iteration %d, diff = %f\n", iteration, global_diff);
        }
        
    } while (global_diff > epsilon && iteration < max_iterations);
    
    // Print results
    if (rank == 0) {
        printf("Converged after %d iterations with diff = %f\n", iteration, global_diff);
    }
    
    // Print or visualize the final grid
    print_grid(grid, N, start_row, num_rows);
    
    // Clean up
    free_2d_array(grid, local_rows);
    free_2d_array(new_grid, local_rows);
    free(send_up);
    free(send_down);
    free(recv_up);
    free(recv_down);
    
    MPI_Finalize();
    return 0;
}