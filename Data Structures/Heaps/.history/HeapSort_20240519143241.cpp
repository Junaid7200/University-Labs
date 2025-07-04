#include <iostream>
#include <vector>

using namespace std;

class MaxHeap {
private:
    vector<int> heap;
    int size;
    // the heap methods are the same, just make a normal max heap, nothing interesting here
    void heapifyDown(int index) {
        int largest = index;
        int leftChild = 2 * index + 1;
        int rightChild = 2 * index + 2;

        if (leftChild < size && heap[leftChild] > heap[largest]) {
            largest = leftChild;
        }
        if (rightChild < size && heap[rightChild] > heap[largest]) {
            largest = rightChild;
        }
        if (largest != index) {
            swap(heap[index], heap[largest]);
            heapifyDown(largest);
        }
    }

    void heapifyUp(int index) {
        while (index > 0 && heap[index] > heap[(index - 1) / 2]) {
            swap(heap[index], heap[(index - 1) / 2]);
            index = (index - 1) / 2;
        }
    }

public:
    MaxHeap(vector<int>& array) {
        heap = array;
        size = heap.size();
        for (int i = size / 2 - 1; i >= 0; i--) {
            heapifyDown(i);
        }
    }
// ok, this is the method, its pretty simple.
// say we start with an array {10, 2, 15, 3, 1}, we would swap the root with the last element initially and then decrement the heap size and repeat until the size is greater then 1 
// so, initially, we get a max heap of that array which would be {15, 3, 10, 2, 1}. the size is 5 here

// loop iterations: 
// swap 15 and 1. size is 4 and array is {1, 3, 10, 2, 15} and value of counter would be 4
// swap 2 and 1, size is 3 now and array is {3, 1, } and the value of the counter would be 3
    void heapSort() {
        for (int i = size - 1; i >= 1; i--) {
            swap(heap[0], heap[i]);
            size--;
            heapifyDown(0);
        }
    }

    void display() {
        for (int i : heap) {
            cout << i << " ";
        }
        cout << endl;
    }
};

int main() {
    vector<int> array = {10, 2, 15, 3, 1};

    MaxHeap maxHeap(array);
    cout << "Max Heap: ";
    maxHeap.display();

    maxHeap.heapSort();
    cout << "Sorted Array: ";
    maxHeap.display();

    return 0;
}
