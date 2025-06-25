#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define MAX_SIZE 1024

void initialize_matrix(double A[MAX_SIZE][MAX_SIZE], int N) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            A[i][j] = (i + j) * 0.01;
}

// Standard matrix addition (no tiling)
void matrix_addition_standard(double A[MAX_SIZE][MAX_SIZE], double B[MAX_SIZE][MAX_SIZE], int N) {
    double start = omp_get_wtime();

    #pragma omp parallel for collapse(2)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] += B[i][j];
        }
    }

    double end = omp_get_wtime();
    printf("Standard addition time: %.6f sec\n", end - start);
}

// Tiled matrix addition
void matrix_addition_tiled(double A[MAX_SIZE][MAX_SIZE], double B[MAX_SIZE][MAX_SIZE], int N, int tile_size) {
    double start = omp_get_wtime();

    #pragma omp parallel for collapse(2)
    for (int ii = 0; ii < N; ii += tile_size) {
        for (int jj = 0; jj < N; jj += tile_size) {
            for (int i = ii; i < ii + tile_size && i < N; i++) {
                for (int j = jj; j < jj + tile_size && j < N; j++) {
                    A[i][j] += B[i][j];
                }
            }
        }
    }

    double end = omp_get_wtime();
    printf("Tiled addition time (tile=%d): %.6f sec\n", tile_size, end - start);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <matrix_size> <tile_size>\n", argv[0]);
        return 1;
    }

    int N = atoi(argv[1]);
    int tile_size = atoi(argv[2]);

    if (N > MAX_SIZE || tile_size <= 0 || tile_size > N) {
        printf("Error: Matrix size must be <= %d and tile size must be positive and <= matrix size\n", MAX_SIZE);
        return 1;
    }

    static double A[MAX_SIZE][MAX_SIZE], B[MAX_SIZE][MAX_SIZE];

    initialize_matrix(A, N);
    initialize_matrix(B, N);

    printf("Comparing matrix addition methods with matrix size %dx%d and tile size %d\n", N, N, tile_size);

    matrix_addition_standard(A, B, N);

    initialize_matrix(A, N); // Reinitialize to ensure fair comparison

    matrix_addition_tiled(A, B, N, tile_size);

    return 0;
}
