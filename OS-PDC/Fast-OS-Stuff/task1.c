#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 4  // Matrix dimension (N×N)

// Global matrices
int A[N][N];
int B[N][N];
int C[N][N];

// Mutex array to protect each cell in result matrix
pthread_mutex_t mutex[N][N];

// Thread argument structure
typedef struct {
    int i;  // Row index
    int j;  // Column index
} ThreadArg;

// Thread function to compute a single element C[i][j]
void* compute_element(void* arg) {
    ThreadArg* data = (ThreadArg*)arg;
    int i = data->i;
    int j = data->j;
    int sum = 0;
    
    // Compute the dot product for this cell
    for (int k = 0; k < N; k++) {
        sum += A[i][k] * B[k][j];
    }
    
    // Lock the mutex for this cell before writing
    pthread_mutex_lock(&mutex[i][j]);
    C[i][j] = sum;
    pthread_mutex_unlock(&mutex[i][j]);
    
    free(arg);  // Free the argument memory
    return NULL;
}

// Initialize matrices with sample values
void init_matrices() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = i + j;
            B[i][j] = i * j + 1;
            C[i][j] = 0;
        }
    }
}

// Print a matrix
void print_matrix(int matrix[N][N], const char* name) {
    printf("Matrix %s:\n", name);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    pthread_t threads[N*N];
    int thread_count = 0;
    
    // Initialize matrices
    init_matrices();
    
    // Initialize mutexes
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            pthread_mutex_init(&mutex[i][j], NULL);
        }
    }
    
    // Create threads for each element of the result matrix
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            ThreadArg* arg = (ThreadArg*)malloc(sizeof(ThreadArg));
            arg->i = i;
            arg->j = j;
            
            if (pthread_create(&threads[thread_count++], NULL, compute_element, arg) != 0) {
                perror("Thread creation failed");
                exit(EXIT_FAILURE);
            }
        }
    }
    
    // Wait for all threads to finish
    for (int t = 0; t < N*N; t++) {
        pthread_join(threads[t], NULL);
    }
    
    // Destroy mutexes
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            pthread_mutex_destroy(&mutex[i][j]);
        }
    }
    
    // Print the matrices
    print_matrix(A, "A");
    print_matrix(B, "B");
    print_matrix(C, "C (Result)");
    
    return 0;
}
