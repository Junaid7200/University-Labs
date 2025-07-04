// need to learn heap to properly understand this

#include <iostream>
using namespace std;

const int MAX_SIZE = 100; // Maximum size of the priority queue

class PriorityQueue {
private:
    int arr[MAX_SIZE];
    int size;

public:
    // Constructor
    PriorityQueue() : size(0) {}

    // Check if the priority queue is empty
    bool isEmpty() {
        return size == 0;
    }

    // Check if the priority queue is full
    bool isFull() {
        return size == MAX_SIZE;
    }

    // Enqueue an element with its priority
    void enqueue(int data) {
        if (isFull()) {
            cout << "Priority queue is full. Cannot enqueue." << endl;
            return;
        }
        int index = size; // Index where the new element will be inserted
        arr[index] = data; // Insert the new element at the end of the array
        size++;

        // Perform priority-based swapping to maintain the heap property
        while (index > 0 && arr[parent(index)] < arr[index]) {
            swap(arr[parent(index)], arr[index]);
            index = parent(index);
        }
    }

    // Dequeue the element with the highest priority
    int dequeue() {
        if (isEmpty()) {
            cout << "Priority queue is empty. Cannot dequeue." << endl;
            return -1; // Or throw an exception
        }
        int root = arr[0]; // Element with highest priority (at the root)
        arr[0] = arr[size - 1]; // Move the last element to the root
        size--;

        // Perform heapify-down operation to restore the heap property
        heapifyDown(0);

        return root;
    }

    // Display the elements of the priority queue
    void display() {
        if (isEmpty()) {
            cout << "Priority queue is empty." << endl;
            return;
        }
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }

private:
    // Helper function to get the parent index of a node
    int parent(int index) {
        return (index - 1) / 2;
    }

    // Helper function to get the left child index of a node
    int leftChild(int index) {
        return 2 * index + 1;
    }

    // Helper function to get the right child index of a node
    int rightChild(int index) {
        return 2 * index + 2;
    }

    // Helper function to perform heapify-down operation
    void heapifyDown(int index) {
        int left = leftChild(index);
        int right = rightChild(index);
        int largest = index;

        if (left < size && arr[left] > arr[largest]) {
            largest = left;
        }
        if (right < size && arr[right] > arr[largest]) {
            largest = right;
        }

        if (largest != index) {
            swap(arr[index], arr[largest]);
            heapifyDown(largest);
        }
    }
};

// Main function
int main() {
    PriorityQueue pq;
    pq.enqueue(30);
    pq.enqueue(20);
    pq.enqueue(50);
    pq.enqueue(10);

    pq.display(); // Output: 50 30 20 10

    cout << "Dequeued element: " << pq.dequeue() << endl; // Output: Dequeued element: 50

    pq.display(); // Output: 30 10 20

    return 0;
}
