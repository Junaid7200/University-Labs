#include <iostream>

using namespace std;

class MinHeap {
private:
    int *heap;
    int capacity;
    int size;

    // Helper function to heapify upwards
    void heapifyUp(int index) {
        while (index > 0) {
            int parentIndex = (index - 1) / 2;
            if (heap[parentIndex] > heap[index]) {
                swap(heap[parentIndex], heap[index]);
                index = parentIndex;
            } else {
                break;
            }
        }
    }

    // Helper function to heapify downwards
    void heapifyDown(int index) {
        int smallestIndex = index;
        int leftChildIndex = 2 * index + 1;
        int rightChildIndex = 2 * index + 2;

        if (leftChildIndex < size && heap[leftChildIndex] < heap[smallestIndex]) {
            smallestIndex = leftChildIndex;
        }

        if (rightChildIndex < size && heap[rightChildIndex] < heap[smallestIndex]) {
            smallestIndex = rightChildIndex;
        }

        if (smallestIndex != index) {
            swap(heap[index], heap[smallestIndex]);
            heapifyDown(smallestIndex);
        }
    }

public:
    // Constructor
    MinHeap(int cap) {
        capacity = cap;
        heap = new int[capacity];
        size = 0;
    }

    // Destructor
    ~MinHeap() {
        delete[] heap;
    }

    // Insertion operation
    void insert(int val) {
        if (size == capacity) {
            cout << "Heap is full. Cannot insert more elements." << endl;
            return;
        }
        heap[size++] = val;
        heapifyUp(size - 1);
    }

    // Deletion of the minimum element
    int deleteMin() {
        if (size == 0) {
            cout << "Heap is empty. Cannot delete minimum element." << endl;
            return -1; // Or any sentinel value indicating heap is empty
        }

        int minVal = heap[0];
        heap[0] = heap[--size];
        heapifyDown(0);
        return minVal;
    }
};

int main() {
    MinHeap minHeap(10);
    minHeap.insert(10);
    minHeap.insert(5);
    minHeap.insert(8);
    minHeap.insert(3);

    cout << "Min element: " << minHeap.deleteMin() << endl; // Output: 3
    cout << "Min element: " << minHeap.deleteMin() << endl; // Output: 5
    return 0;
}
