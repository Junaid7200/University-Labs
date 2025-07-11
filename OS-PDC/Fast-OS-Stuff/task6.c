#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <sys/time.h>

// Note: This is a simulation of NUMA effects and memory locality
// Real NUMA-aware code would use system-specific APIs like numactl, libnuma, etc.

#define ARRAY_SIZE (128 * 1024 * 1024)  // 128MB array
#define NUM_THREADS 4
#define ITERATIONS 5
#define PAGE_SIZE 4096

// Structure to represent a simple NUMA node
typedef struct {
    char* local_memory;       // Memory local to this node
    int node_id;
    int access_latency_local;  // Simulated latency in microseconds
} NUMANode;

// Global simulated NUMA system
NUMANode nodes[2];  // Simulate a 2-node NUMA system

// Thread argument structure
typedef struct {
    int thread_id;
    int node_id;      // Node where thread is "running"
    int target_node;  // Node to access data from
    long long total_time;
    int iterations;
} ThreadArg;

// Initialize simulated NUMA system
void init_numa_system() {
    // Initialize node 0
    nodes[0].node_id = 0;
    nodes[0].local_memory = (char*)malloc(ARRAY_SIZE);
    nodes[0].access_latency_local = 100;  // 100 microseconds local access latency
    
    // Initialize node 1
    nodes[1].node_id = 1;
    nodes[1].local_memory = (char*)malloc(ARRAY_SIZE);
    nodes[1].access_latency_local = 100;  // 100 microseconds local access latency
    
    // Initialize memory with some data
    for (int i = 0; i < ARRAY_SIZE; i++) {
        nodes[0].local_memory[i] = (char)(i % 256);
        nodes[1].local_memory[i] = (char)(i % 256);
    }
    
    printf("NUMA system initialized with 2 nodes\n");
    printf("Each node has %d MB of local memory\n", ARRAY_SIZE / (1024 * 1024));
}

// Simulate memory access latency
void simulate_latency(int source_node, int target_node) {
    int latency;
    
    if (source_node == target_node) {
        // Local access latency
        latency = nodes[target_node].access_latency_local;
    } else {
        // Remote access latency (3x higher than local)
        latency = nodes[target_node].access_latency_local * 3;
    }
    
    // Simulate the latency with usleep
    usleep(latency);
}

// Thread function to access memory
void* access_memory(void* arg) {
    ThreadArg* thread_arg = (ThreadArg*)arg;
    int thread_id = thread_arg->thread_id;
    int node_id = thread_arg->node_id;
    int target_node = thread_arg->target_node;
    char* memory_to_access = nodes[target_node].local_memory;
    
    char sum = 0;  // Dummy variable to prevent optimization
    struct timeval start, end;
    
    printf("Thread %d (Node %d): Starting memory access on Node %d's memory\n",
           thread_id, node_id, target_node);
    
    gettimeofday(&start, NULL);
    
    // Simulate accessing memory at different page boundaries
    // This pattern forces accessing many different memory pages
    for (int iter = 0; iter < thread_arg->iterations; iter++) {
        for (long i = 0; i < ARRAY_SIZE; i += PAGE_SIZE) {
            sum += memory_to_access[i];
            
            // Simulate appropriate latency based on source and target nodes
            simulate_latency(node_id, target_node);
        }
    }
    
    gettimeofday(&end, NULL);
    
    // Calculate time difference in microseconds
    long long elapsed = (end.tv_sec - start.tv_sec) * 1000000LL + 
                        (end.tv_usec - start.tv_usec);
    
    thread_arg->total_time = elapsed;
    
    printf("Thread %d (Node %d): Finished accessing Node %d's memory in %lld ms\n",
           thread_id, node_id, target_node, elapsed / 1000);
    
    return NULL;
}

void run_experiment(int local_access) {
    pthread_t threads[NUM_THREADS];
    ThreadArg thread_args[NUM_THREADS];
    
    const char* access_type = local_access ? "LOCAL" : "REMOTE";
    printf("\n========== EXPERIMENT: %s MEMORY ACCESS ==========\n", access_type);
    
    // Create threads for the experiment
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args[i].thread_id = i;
        thread_args[i].node_id = i % 2;  // Place threads alternately on nodes 0 and 1
        
        // For local access, target same node; for remote access, target other node
        thread_args[i].target_node = local_access ? thread_args[i].node_id : (thread_args[i].node_id + 1) % 2;
        
        thread_args[i].iterations = ITERATIONS;
        thread_args[i].total_time = 0;
        
        pthread_create(&threads[i], NULL, access_memory, &thread_args[i]);
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Calculate average time
    long long total_time = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_time += thread_args[i].total_time;
    }
    
    double avg_time_ms = (double)total_time / (NUM_THREADS * 1000);
    
    printf("\nResults for %s memory access:\n", access_type);
    printf("Average execution time: %.2f ms\n", avg_time_ms);
}

int main() {
    // Initialize the simulated NUMA system
    init_numa_system();
    
    // Run experiment with local memory access
    run_experiment(1);  // 1 = local access
    
    // Run experiment with remote memory access
    run_experiment(0);  // 0 = remote access
    
    // Explanation of NUMA effects on thread performance
    printf("\n========== EXPLANATION OF NUMA EFFECTS ==========\n");
    printf("Remote Memory Access is Costlier than Local Access because:\n\n");
    
    printf("1. Increased Latency: Accessing memory from a remote node involves\n");
    printf("   traversing through interconnect hardware, adding significant latency\n");
    printf("   compared to accessing local memory.\n\n");
    
    printf("2. Limited Bandwidth: Inter-node connections have lower bandwidth\n");
    printf("   than intra-node memory buses, restricting data transfer rates.\n\n");
    
    printf("3. Interconnect Contention: Multiple nodes competing for the same\n");
    printf("   interconnect paths can cause contention and additional delays.\n\n");
    
    printf("Impact on Shared Memory Thread Performance:\n\n");
    
    printf("1. Thread Placement: Threads should ideally be placed on nodes where\n");
    printf("   their most frequently accessed data resides to minimize remote accesses.\n\n");
    
    printf("2. Memory Allocation Policy: Memory should be allocated from the same\n");
    printf("   node where the accessing thread runs (first-touch policy).\n\n");
    
    printf("3. Data Partitioning: Workloads should be partitioned so threads primarily\n");
    printf("   access local memory, minimizing cross-node dependencies.\n\n");
    
    printf("4. Cache Coherence Overhead: NUMA systems require complex cache coherence\n");
    printf("   protocols across nodes, adding overhead for shared data.\n\n");
    
    printf("5. Load Balancing: Even distribution of computational load must be\n");
    printf("   balanced against data locality concerns.\n");
    
    // Clean up
    free(nodes[0].local_memory);
    free(nodes[1].local_memory);
    
    return 0;
}
