#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY_ITEMS 10
#define NUM_CUSTOMERS 20
#define MAX_RETRIES 5

// Structure for inventory item
typedef struct {
    int id;
    char name[50];
    int stock;
    pthread_mutex_t lock;
} InventoryItem;

// Structure for shopping cart
typedef struct {
    int customer_id;
    int item_id;
    int quantity;
} CartItem;

// Global inventory
InventoryItem inventory[MAX_INVENTORY_ITEMS];

// Function prototypes
void initialize_inventory();
void display_inventory();
void* checkout_with_lock(void* arg);
void* checkout_with_trylock(void* arg);

// Initialize inventory with sample items
void initialize_inventory() {
    char* item_names[MAX_INVENTORY_ITEMS] = {
        "Laptop", "Phone", "Tablet", "Keyboard", "Mouse",
        "Monitor", "Printer", "Headphones", "Speaker", "Camera"
    };
    
    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++) {
        inventory[i].id = i;
        strcpy(inventory[i].name, item_names[i]);
        inventory[i].stock = 10;  // Start with 10 of each item
        pthread_mutex_init(&inventory[i].lock, NULL);
    }
}

// Display current inventory status
void display_inventory() {
    printf("\n===== CURRENT INVENTORY =====\n");
    printf("ID | Name       | Stock\n");
    printf("-------------------------\n");
    
    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++) {
        printf("%2d | %-10s | %5d\n", inventory[i].id, inventory[i].name, inventory[i].stock);
    }
    printf("============================\n\n");
}

// Checkout function using pthread_mutex_lock
void* checkout_with_lock(void* arg) {
    CartItem* cart = (CartItem*)arg;
    int item_id = cart->item_id;
    int quantity = cart->quantity;
    int customer_id = cart->customer_id;
    
    // Acquire the lock for this item
    pthread_mutex_lock(&inventory[item_id].lock);
    
    printf("Customer %2d: Attempting to purchase %d %s(s)\n", 
           customer_id, quantity, inventory[item_id].name);
    
    // Check if enough stock is available
    if (inventory[item_id].stock >= quantity) {
        // Simulate some processing time
        usleep(rand() % 100000);
        
        // Update inventory
        inventory[item_id].stock -= quantity;
        printf("Customer %2d: Successfully purchased %d %s(s). Remaining stock: %d\n", 
               customer_id, quantity, inventory[item_id].name, inventory[item_id].stock);
    } else {
        printf("Customer %2d: Failed to purchase %d %s(s). Insufficient stock: %d\n", 
               customer_id, quantity, inventory[item_id].name, inventory[item_id].stock);
    }
    
    // Release the lock
    pthread_mutex_unlock(&inventory[item_id].lock);
    
    free(cart);
    return NULL;
}

// Checkout function using pthread_mutex_trylock
void* checkout_with_trylock(void* arg) {
    CartItem* cart = (CartItem*)arg;
    int item_id = cart->item_id;
    int quantity = cart->quantity;
    int customer_id = cart->customer_id;
    int retries = 0;
    
    while (retries < MAX_RETRIES) {
        // Try to acquire the lock
        if (pthread_mutex_trylock(&inventory[item_id].lock) == 0) {
            printf("Customer %2d: Attempting to purchase %d %s(s)\n", 
                   customer_id, quantity, inventory[item_id].name);
            
            // Check if enough stock is available
            if (inventory[item_id].stock >= quantity) {
                // Simulate some processing time
                usleep(rand() % 100000);
                
                // Update inventory
                inventory[item_id].stock -= quantity;
                printf("Customer %2d: Successfully purchased %d %s(s). Remaining stock: %d\n", 
                       customer_id, quantity, inventory[item_id].name, inventory[item_id].stock);
            } else {
                printf("Customer %2d: Failed to purchase %d %s(s). Insufficient stock: %d\n", 
                       customer_id, quantity, inventory[item_id].name, inventory[item_id].stock);
            }
            
            // Release the lock
            pthread_mutex_unlock(&inventory[item_id].lock);
            free(cart);
            return NULL;
        } else {
            printf("Customer %2d: Lock busy for %s, retrying (%d/%d)...\n", 
                   customer_id, inventory[item_id].name, retries+1, MAX_RETRIES);
            retries++;
            usleep(50000);  // Wait before retrying
        }
    }
    
    printf("Customer %2d: Gave up after %d retries to purchase %s\n", 
           customer_id, MAX_RETRIES, inventory[item_id].name);
    
    free(cart);
    return NULL;
}

int main() {
    // Seed random number generator
    srand(time(NULL));
    
    // Initialize inventory
    initialize_inventory();
    
    // Display initial inventory
    display_inventory();
    
    // Test with pthread_mutex_lock
    printf("\n===== TESTING WITH PTHREAD_MUTEX_LOCK =====\n\n");
    
    pthread_t lock_threads[NUM_CUSTOMERS];
    
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        CartItem* cart = (CartItem*)malloc(sizeof(CartItem));
        cart->customer_id = i+1;
        cart->item_id = rand() % MAX_INVENTORY_ITEMS;
        cart->quantity = 1 + rand() % 3;  // Purchase 1-3 items
        
        pthread_create(&lock_threads[i], NULL, checkout_with_lock, cart);
        
        // Small delay between customer arrivals
        usleep(10000);
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_join(lock_threads[i], NULL);
    }
    
    // Display inventory after lock test
    display_inventory();
    
    // Reset inventory for trylock test
    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++) {
        inventory[i].stock = 10;
    }
    
    printf("\n===== TESTING WITH PTHREAD_MUTEX_TRYLOCK =====\n\n");
    
    pthread_t trylock_threads[NUM_CUSTOMERS];
    
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        CartItem* cart = (CartItem*)malloc(sizeof(CartItem));
        cart->customer_id = i+1;
        cart->item_id = rand() % MAX_INVENTORY_ITEMS;
        cart->quantity = 1 + rand() % 3;  // Purchase 1-3 items
        
        pthread_create(&trylock_threads[i], NULL, checkout_with_trylock, cart);
        
        // Small delay between customer arrivals
        usleep(10000);
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_join(trylock_threads[i], NULL);
    }
    
    // Display inventory after trylock test
    display_inventory();
    
    // Clean up mutexes
    for (int i = 0; i < MAX_INVENTORY_ITEMS; i++) {
        pthread_mutex_destroy(&inventory[i].lock);
    }
    
    // Analysis conclusion
    printf("\n===== ANALYSIS =====\n");
    printf("Using pthread_mutex_lock:\n");
    printf("- Ensures all checkout operations complete eventually\n");
    printf("- Provides orderly access to inventory\n");
    printf("- Guarantees data consistency\n");
    printf("- May cause some delay during high concurrency\n\n");
    
    printf("Using pthread_mutex_trylock:\n");
    printf("- Non-blocking, returns immediately if lock is busy\n");
    printf("- Requires retry logic which adds complexity\n");
    printf("- May result in failed checkouts if locks are busy\n");
    printf("- Can lead to customer frustration if retries exceed patience\n\n");
    
    printf("Conclusion: For checkout systems, pthread_mutex_lock is generally preferable as it\n");
    printf("ensures transaction completion and data consistency, which are critical for\n");
    printf("e-commerce systems. A failed checkout is worse for user experience than a\n");
    printf("slightly delayed but successful one.\n");
    
    return 0;
}
