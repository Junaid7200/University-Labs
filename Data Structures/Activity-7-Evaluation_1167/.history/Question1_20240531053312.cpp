#include <iostream>
using namespace std;


class MinHeap {
public:
int capacity;
int currentSize;
int *heap;

MinHeap(int capacity) {
    this->capacity = capacity;
    heap = new int[capacity];
}

void swap(int& parent, int& child) {
int temp = parent;
parent = child;
child = temp;
}

void heapifyup(int index) {
while (index > 0) {
int parent = (index - 1) / 2;
if (heap[index] < heap[parent]) {
    swap(heap[index], heap[parent]);
}

}
};



};



int main () {





return 0;
}