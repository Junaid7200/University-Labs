#include <iostream>

using namespace std;

class MaxHeap {
private:
    int *heap; // dynamic array
    int capacity; // the max amount of elements we can insert into the heap
    int currentSize; // the current number of elements in the heap currently

    // Helper function to heapify upwards
    void heapifyUp(int index) {
        while (index > 0) {
            int parentIndex = (index - 1) / 2;
            if (heap[parentIndex] < heap[index]) {
                swap(heap[parentIndex], heap[index]);
                index = parentIndex;
            } else {
                break;
            }
        }
    }

    // Helper function to heapify downwards
    void heapifyDown(int index) {
        int largestIndex = index;
        int leftChildIndex = 2 * index + 1;
        int rightChildIndex = 2 * index + 2;

        if (leftChildIndex < currentSize && heap[leftChildIndex] > heap[largestIndex]) {
            largestIndex = leftChildIndex;
        }

        if (rightChildIndex < currentSize && heap[rightChildIndex] > heap[largestIndex]) {
            largestIndex = rightChildIndex;
        }

        if (largestIndex != index) {
            swap(heap[index], heap[largestIndex]); // Built-in method that swaps the 2 values provided
            heapifyDown(largestIndex);
        }
    }

public:
    MaxHeap(int cap) {
        capacity = cap;
        heap = new int[capacity];
        currentSize = 0;
    }

    ~MaxHeap() {
        delete[] heap;
    }

    // Insertion operation
    void insert(int val) {
        if (currentSize == capacity) {
            cout << "Heap is full. Cannot insert more elements." << endl;
            return;
        }
        heap[currentSize++] = val;
        heapifyUp(currentSize - 1);
    }

    // Deletion of the maximum element
    int deleteMax() {
        if (currentSize == 0) {
            cout << "Heap is empty. Cannot delete maximum element." << endl;
            return -1; // Or any sentinel value indicating heap is empty
        }

        int maxVal = heap[0];
        heap[0] = heap[--currentSize];
        heapifyDown(0);
        return maxVal;
    }

    // Deletion of an element at a given index
    void deleteAtIndex(int index) {
        if (index < 0 || index >= currentSize) {
            cout << "Index out of range." << endl;
            return;
        }

        if (index == currentSize - 1) {
            // If deleting the last element, simply decrease the size
            currentSize--;
            return;
        }

        // Replace the element at the given index with the last element
        heap[index] = heap[currentSize - 1];
        currentSize--;

        // Restore the heap property by heapifying in both directions
        heapifyDown(index);
        heapifyUp(index);
    }

    int getMax() {
        return heap[0];
    }

    int getMin() {
        int temp = heap[0];
        for (int i = 0; i < currentSize; i++) {
            if (temp > heap[i]) {
                temp = heap[i];
            }
        }
        return temp;
    }

    void displayHeap() {
        for (int i = 0; i < currentSize; i++) {
            cout << heap[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    MaxHeap maxHeap(10);
    maxHeap.insert(2);
    maxHeap.insert(15);
    maxHeap.insert(1);
    maxHeap.insert(3);
    maxHeap.insert(4);
    maxHeap.insert(5);
    maxHeap.insert(6);
    maxHeap.insert(20);
    maxHeap.insert(12);
    maxHeap.insert(13);

    maxHeap.displayHeap();
    maxHeap.deleteAtIndex(5);
    maxHeap.deleteAtIndex(7);
    maxHeap.displayHeap();

    cout << "Maximum: " << maxHeap.getMax() << endl;
    cout << "Minimum: " << maxHeap.getMin() << endl;

    return 0;
}
