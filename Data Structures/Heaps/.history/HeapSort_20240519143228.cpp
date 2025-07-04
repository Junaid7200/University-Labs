#include <iostream>
#include <vector>

class MaxHeap {
private:
    std::vector<int> heap;
    int size;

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
            std::swap(heap[index], heap[largest]);
            heapifyDown(largest);
        }
    }

    void heapifyUp(int index) {
        while (index > 0 && heap[index] > heap[(index - 1) / 2]) {
            std::swap(heap[index], heap[(index - 1) / 2]);
            index = (index - 1) / 2;
        }
    }

public:
    MaxHeap(std::vector<int>& array) {
        heap = array;
        size = heap.size();
        for (int i = size / 2 - 1; i >= 0; i--) {
            heapifyDown(i);
        }
    }

    void heapSort() {
        for (int i = size - 1; i >= 1; i--) {
            std::swap(heap[0], heap[i]);
            size--;
            heapifyDown(0);
        }
    }

    void display() {
        for (int i : heap) {
            std::cout << i << " ";
        }
        std::cout << std::endl;
    }
};

int main() {
    std::vector<int> array = {10, 2, 15, 3, 1};

    MaxHeap maxHeap(array);
    std::cout << "Max Heap: ";
    maxHeap.display();

    maxHeap.heapSort();
    std::cout << "Sorted Array: ";
    maxHeap.display();

    return 0;
}
