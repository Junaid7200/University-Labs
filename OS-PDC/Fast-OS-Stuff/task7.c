#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

// Image dimensions
#define WIDTH 4096
#define HEIGHT 4096

// Number of threads to test
#define MAX_THREADS 16

// RGB Image pixel structure
typedef struct {
    unsigned char r, g, b;
} Pixel;

// Global image buffers
Pixel *input_image;
Pixel *output_image;
Pixel *output_image_seq;  // For sequential processing result (reference)

// Thread argument structure
typedef struct {
    int thread_id;
    int total_threads;
    double execution_time;
} ThreadArg;

// Function to allocate memory for an image
Pixel* allocate_image() {
    Pixel *img = (Pixel*)malloc(WIDTH * HEIGHT * sizeof(Pixel));
    if (!img) {
        perror("Failed to allocate memory for image");
        exit(EXIT_FAILURE);
    }
    return img;
}

// Function to initialize an image with random data
void initialize_image(Pixel *img) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int index = i * WIDTH + j;
            img[index].r = rand() % 256;
            img[index].g = rand() % 256;
            img[index].b = rand() % 256;
        }
    }
}

// Sequential grayscale conversion
void convert_to_grayscale_sequential() {
    clock_t start, end;
    start = clock();
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int index = i * WIDTH + j;
            // Standard grayscale conversion formula
            unsigned char gray = (unsigned char)(
                0.299 * input_image[index].r + 
                0.587 * input_image[index].g + 
                0.114 * input_image[index].b
            );
            output_image_seq[index].r = gray;
            output_image_seq[index].g = gray;
            output_image_seq[index].b = gray;
        }
    }
    
    end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Sequential Execution Time: %.6f seconds\n", time_taken);
}

// Thread function for parallel grayscale conversion
void* convert_to_grayscale_parallel(void *arg) {
    ThreadArg *thread_arg = (ThreadArg*)arg;
    int thread_id = thread_arg->thread_id;
    int total_threads = thread_arg->total_threads;
    
    // Calculate the range of rows this thread should process
    int rows_per_thread = HEIGHT / total_threads;
    int start_row = thread_id * rows_per_thread;
    int end_row = (thread_id == total_threads - 1) ? HEIGHT : start_row + rows_per_thread;
    
    clock_t start_time = clock();
    
    // Process assigned rows
    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int index = i * WIDTH + j;
            // Standard grayscale conversion formula
            unsigned char gray = (unsigned char)(
                0.299 * input_image[index].r + 
                0.587 * input_image[index].g + 
                0.114 * input_image[index].b
            );
            output_image[index].r = gray;
            output_image[index].g = gray;
            output_image[index].b = gray;
        }
    }
    
    clock_t end_time = clock();
    thread_arg->execution_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    
    return NULL;
}

// Verify that parallel output matches sequential output
int verify_results() {
    for (int i = 0; i < HEIGHT * WIDTH; i++) {
        if (output_image[i].r != output_image_seq[i].r ||
            output_image[i].g != output_image_seq[i].g ||
            output_image[i].b != output_image_seq[i].b) {
            return 0;  // Results don't match
        }
    }
    return 1;  // Results match
}

// Run the parallel experiment with a specified number of threads
double run_parallel_experiment(int num_threads) {
    pthread_t threads[num_threads];
    ThreadArg thread_args[num_threads];
    
    clock_t total_start, total_end;
    total_start = clock();
    
    // Create threads
    for (int i = 0; i < num_threads; i++) {
        thread_args[i].thread_id = i;
        thread_args[i].total_threads = num_threads;
        pthread_create(&threads[i], NULL, convert_to_grayscale_parallel, &thread_args[i]);
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    
    total_end = clock();
    double total_time = ((double)(total_end - total_start)) / CLOCKS_PER_SEC;
    
    // Calculate average thread time
    double avg_thread_time = 0;
    for (int i = 0; i < num_threads; i++) {
        avg_thread_time += thread_args[i].execution_time;
    }
    avg_thread_time /= num_threads;
    
    printf("Parallel (%2d threads): Total Time = %.6f s, Avg Thread Time = %.6f s\n", 
           num_threads, total_time, avg_thread_time);
    
    // Verify results match the sequential version
    if (!verify_results()) {
        printf("ERROR: Parallel results don't match sequential results!\n");
    }
    
    return total_time;
}

// Analyze scalability and memory access patterns
void analyze_results(double times[], int max_threads) {
    printf("\n===== SCALABILITY ANALYSIS =====\n");
    
    double base_time = times[0];  // Single-threaded time
    
    printf("Threads | Execution Time | Speedup | Efficiency\n");
    printf("--------------------------------------------\n");
    
    for (int i = 0; i < max_threads; i++) {
        int num_threads = i + 1;
        double speedup = base_time / times[i];
        double efficiency = speedup / num_threads * 100.0;
        
        printf("%7d | %14.6f | %7.2f | %9.2f%%\n", 
               num_threads, times[i], speedup, efficiency);
    }
}

int main() {
    // Seed random number generator
    srand(time(NULL));
    
    // Allocate memory for images
    input_image = allocate_image();
    output_image = allocate_image();
    output_image_seq = allocate_image();
    
    // Initialize input image with random data
    initialize_image(input_image);
    
    printf("\n===== IMAGE GRAYSCALE CONVERSION PERFORMANCE TEST =====\n");
    printf("Image dimensions: %d x %d pixels\n", WIDTH, HEIGHT);
    printf("Image size: %.2f MB\n\n", (WIDTH * HEIGHT * sizeof(Pixel)) / (1024.0 * 1024.0));
    
    // Run sequential version as baseline
    convert_to_grayscale_sequential();
    
    // Run parallel experiments with different thread counts
    double execution_times[MAX_THREADS];
    
    for (int num_threads = 1; num_threads <= MAX_THREADS; num_threads++) {
        // Reset output image
        memset(output_image, 0, WIDTH * HEIGHT * sizeof(Pixel));
        
        // Run experiment with current thread count
        execution_times[num_threads-1] = run_parallel_experiment(num_threads);
    }
    
    // Analyze scalability results
    analyze_results(execution_times, MAX_THREADS);
    
    // Explanation of memory access patterns and NUMA effects
    printf("\n===== IMPACT OF MEMORY ACCESS PATTERNS =====\n");
    printf("1. Row-wise Processing: The implementation processes the image in row-wise\n");
    printf("   chunks, which has good spatial locality due to the way images are stored\n");
    printf("   in memory (row-major order).\n\n");
    
    printf("2. Cache Behavior: Each thread operates on contiguous blocks of memory,\n");
    printf("   which maximizes cache utilization and reduces cache misses.\n\n");
    
    printf("3. NUMA Considerations: On NUMA systems, memory allocation should ideally\n");
    printf("   follow the first-touch policy, where memory is allocated on the node\n");
    printf("   where it's first accessed.\n\n");
    
    printf("4. Thread-to-Core Mapping: For optimal performance, threads should be pinned\n");
    printf("   to cores within the same NUMA node as their data.\n\n");
    
    printf("5. Scalability Limitations: As thread count increases beyond the number of\n");
    printf("   physical cores, performance may degrade due to:\n");
    printf("   - Context switching overhead\n");
    printf("   - Cache thrashing\n");
    printf("   - Memory bandwidth saturation\n");
    printf("   - NUMA remote access penalties\n\n");
    
    printf("6. Ideal NUMA Strategy: For image processing applications, the optimal\n");
    printf("   strategy is to partition the image into regions that align with NUMA\n");
    printf("   domains and ensure threads process data from their local node.\n");
    
    // Clean up
    free(input_image);
    free(output_image);
    free(output_image_seq);
    
    return 0;
}
