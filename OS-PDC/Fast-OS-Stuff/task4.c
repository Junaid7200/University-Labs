#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ORDERS 20
#define MAX_ITEMS_PER_ORDER 5
#define NUM_USERS 5

// Inventory item structure
typedef struct {
    int id;
    char name[50];
    int stock;
    pthread_mutex_t lock;  // Per-item lock for fine-grained locking
} InventoryItem;

// Order structure
typedef struct {
    int order_id;
    int user_id;
    int items[MAX_ITEMS_PER_ORDER];
    int quantities[MAX_ITEMS_PER_ORDER];
    int item_count;
} Order;

// Global inventory
InventoryItem inventory[MAX_ITEMS];

// Global mutex for inventory access (for global lock approach)
pthread_mutex_t inventory_mutex;

// Function to initialize inventory
void init_inventory() {
    char* item_names[MAX_ITEMS] = {
        "Laptop", "Phone", "Tablet", "Monitor", "Keyboard",
        "Mouse", "Headphones", "Camera", "Printer", "Speaker"
    };
    
    for (int i = 0; i < MAX_ITEMS; i++) {
        inventory[i].id = i + 1;
        strcpy(inventory[i].name, item_names[i]);
        inventory[i].stock = 10 + rand() % 20;  // Random stock between 10-29
        pthread_mutex_init(&inventory[i].lock, NULL);
    }
}

// Function to display inventory
void display_inventory() {
    printf("\n==== Current Inventory ====\n");
    printf("ID  | Name        | Stock\n");
    printf("-------------------------\n");
    
    // Use global lock to ensure consistent view of inventory during display
    pthread_mutex_lock(&inventory_mutex);
    
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%-3d | %-11s | %d\n", 
               inventory[i].id, 
               inventory[i].name, 
               inventory[i].stock);
    }
    
    pthread_mutex_unlock(&inventory_mutex);
    printf("===========================\n\n");
}

// Function to create a random order
Order create_random_order(int order_id, int user_id) {
    Order order;
    order.order_id = order_id;
    order.user_id = user_id;
    
    // Random number of items (1-5)
    order.item_count = 1 + rand() % MAX_ITEMS_PER_ORDER;
    
    // Select random items and quantities
    for (int i = 0; i < order.item_count; i++) {
        order.items[i] = rand() % MAX_ITEMS;
        order.quantities[i] = 1 + rand() % 3;  // Random quantity (1-3)
    }
    
    return order;
}

// Function to process an order using fine-grained locking
void* process_order_fine_grained(void* arg) {
    Order* order = (Order*)arg;
    int user_id = order->user_id;
    int order_id = order->order_id;
    
    printf("User %d: Processing order #%d with %d items\n", 
           user_id, order_id, order->item_count);
    
    // Check if all items are available in sufficient quantity
    int can_fulfill = 1;
    
    // First, acquire all locks in a consistent order to prevent deadlocks
    // We'll lock items in order of their IDs
    int item_indices[MAX_ITEMS_PER_ORDER];
    int sorted_indices[MAX_ITEMS_PER_ORDER];
    
    // Copy item indices and create a sorted index list
    for (int i = 0; i < order->item_count; i++) {
        item_indices[i] = order->items[i];
        sorted_indices[i] = i;
    }
    
    // Simple bubble sort on item IDs for lock acquisition order
    for (int i = 0; i < order->item_count - 1; i++) {
        for (int j = 0; j < order->item_count - i - 1; j++) {
            if (item_indices[sorted_indices[j]] > item_indices[sorted_indices[j+1]]) {
                int temp = sorted_indices[j];
                sorted_indices[j] = sorted_indices[j+1];
                sorted_indices[j+1] = temp;
            }
        }
    }
    
    // Acquire locks in sorted order
    for (int i = 0; i < order->item_count; i++) {
        int idx = item_indices[sorted_indices[i]];
        pthread_mutex_lock(&inventory[idx].lock);
    }
    
    // Check stock availability
    for (int i = 0; i < order->item_count; i++) {
        int item_idx = order->items[i];
        int quantity = order->quantities[i];
        
        if (inventory[item_idx].stock < quantity) {
            can_fulfill = 0;
            printf("User %d: Insufficient stock for item %s in order #%d\n", 
                   user_id, inventory[item_idx].name, order_id);
            break;
        }
    }
    
    // If all items are available, fulfill the order
    if (can_fulfill) {
        for (int i = 0; i < order->item_count; i++) {
            int item_idx = order->items[i];
            int quantity = order->quantities[i];
            
            // Update inventory
            inventory[item_idx].stock -= quantity;
            
            printf("User %d: Order #%d - Purchased %d %s(s), Remaining: %d\n",
                   user_id, order_id, quantity, 
                   inventory[item_idx].name, 
                   inventory[item_idx].stock);
        }
        printf("User %d: Order #%d fulfilled successfully\n", user_id, order_id);
    } else {
        printf("User %d: Order #%d could not be fulfilled\n", user_id, order_id);
    }
    
    // Release all locks in reverse order
    for (int i = order->item_count - 1; i >= 0; i--) {
        int idx = item_indices[sorted_indices[i]];
        pthread_mutex_unlock(&inventory[idx].lock);
    }
    
    free(order);
    return NULL;
}

// Function to process an order using global locking
void* process_order_global_lock(void* arg) {
    Order* order = (Order*)arg;
    int user_id = order->user_id;
    int order_id = order->order_id;
    
    printf("User %d: Processing order #%d with %d items\n", 
           user_id, order_id, order->item_count);
    
    // Acquire global inventory lock
    pthread_mutex_lock(&inventory_mutex);
    
    // Check if all items are available in sufficient quantity
    int can_fulfill = 1;
    for (int i = 0; i < order->item_count; i++) {
        int item_idx = order->items[i];
        int quantity = order->quantities[i];
        
        if (inventory[item_idx].stock < quantity) {
            can_fulfill = 0;
            printf("User %d: Insufficient stock for item %s in order #%d\n", 
                   user_id, inventory[item_idx].name, order_id);
            break;
        }
    }
    
    // If all items are available, fulfill the order
    if (can_fulfill) {
        for (int i = 0; i < order->item_count; i++) {
            int item_idx = order->items[i];
            int quantity = order->quantities[i];
            
            // Update inventory
            inventory[item_idx].stock -= quantity;
            
            printf("User %d: Order #%d - Purchased %d %s(s), Remaining: %d\n",
                   user_id, order_id, quantity, 
                   inventory[item_idx].name, 
                   inventory[item_idx].stock);
        }
        printf("User %d: Order #%d fulfilled successfully\n", user_id, order_id);
    } else {
        printf("User %d: Order #%d could not be fulfilled\n", user_id, order_id);
    }
    
    // Release global inventory lock
    pthread_mutex_unlock(&inventory_mutex);
    
    free(order);
    return NULL;
}

int main() {
    // Seed random number generator
    srand(time(NULL));
    
    // Initialize mutexes
    pthread_mutex_init(&inventory_mutex, NULL);
    
    // Initialize inventory
    init_inventory();
    
    // Display initial inventory
    display_inventory();
    
    // For demonstration, we'll run both approaches separately
    printf("\n=== APPROACH 1: FINE-GRAINED LOCKS (PER-ITEM) ===\n");
    
    // Create user threads with fine-grained locking
    pthread_t fine_threads[NUM_USERS * 2];
    int order_count = 0;
    
    for (int u = 0; u < NUM_USERS; u++) {
        // Each user places 2 orders
        for (int o = 0; o < 2; o++) {
            Order* order = (Order*)malloc(sizeof(Order));
            *order = create_random_order(++order_count, u + 1);
            
            pthread_create(&fine_threads[u*2+o], NULL, process_order_fine_grained, order);
            
            // Small delay between order creations
            usleep(100000);
        }
    }
    
    // Wait for all fine-grained threads to complete
    for (int i = 0; i < NUM_USERS * 2; i++) {
        pthread_join(fine_threads[i], NULL);
    }
    
    // Display inventory after fine-grained approach
    display_inventory();
    
    // Reset inventory for the second approach
    init_inventory();
    
    printf("\n=== APPROACH 2: GLOBAL LOCK (WHOLE INVENTORY) ===\n");
    
    // Create user threads with global locking
    pthread_t global_threads[NUM_USERS * 2];
    order_count = 0;
    
    for (int u = 0; u < NUM_USERS; u++) {
        // Each user places 2 orders
        for (int o = 0; o < 2; o++) {
            Order* order = (Order*)malloc(sizeof(Order));
            *order = create_random_order(++order_count, u + 1);
            
            pthread_create(&global_threads[u*2+o], NULL, process_order_global_lock, order);
            
            // Small delay between order creations
            usleep(100000);
        }
    }
    
    // Wait for all global lock threads to complete
    for (int i = 0; i < NUM_USERS * 2; i++) {
        pthread_join(global_threads[i], NULL);
    }
    
    // Display inventory after global lock approach
    display_inventory();
    
    // Clean up mutexes
    pthread_mutex_destroy(&inventory_mutex);
    for (int i = 0; i < MAX_ITEMS; i++) {
        pthread_mutex_destroy(&inventory[i].lock);
    }
    
    printf("\n=== COMPARISON BETWEEN THE TWO APPROACHES ===\n");
    printf("1. Fine-grained locks (per-item):\n");
    printf("   - Advantages: Higher concurrency, better performance with many threads\n");
    printf("   - Disadvantages: More complex implementation, potential for deadlocks\n\n");
    
    printf("2. Global lock (whole inventory):\n");
    printf("   - Advantages: Simpler implementation, no deadlock concerns\n");
    printf("   - Disadvantages: Lower concurrency, potential bottleneck with many threads\n\n");
    
    printf("For this specific inventory system, fine-grained locks would be better because:\n");
    printf("- Multiple users can access different items simultaneously\n");
    printf("- The inventory may be large and accessed frequently\n");
    printf("- We implemented a consistent lock acquisition order to prevent deadlocks\n");
    
    return 0;
}
