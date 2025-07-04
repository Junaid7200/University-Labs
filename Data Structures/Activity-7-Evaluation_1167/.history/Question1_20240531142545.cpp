#include <iostream>
using namespace std;

class MinHeap {
    public:
    int capacity;
    int currentSize;
    int* heap;

MinHeap(int capacity) {
    this->capacity = capacity;
    heap = new int[capacity];
    currentSize = 0;
}

void Swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void heapifyup (int index){
    while (index > 0) {
    int smallest = index;
    int parent = (index - 1) / 2;
    
    if (heap[parent] > heap[smallest]) {
        Swap(heap[parent], heap[smallest]);
        index = parent;
    }
}
}

void heapifydown (int index) {
    int smallest = index;
    int left = index * 2 + 1;
    int right = index * 2 + 2;

    if (left < currentSize && heap[left] < heap[smallest]) {
        smallest = left;
    }

    if (right < currentSize && heap[right] < heap[smallest]) {
        smallest = right;
    }

    if (index != smallest) {
        Swap(heap[smallest], heap[index]);
        heapifydown(smallest);
    }
}

void insert (int d) {
    if (currentSize == 0) {
        heap[0] = d;
        return;
    }
    else {
        heap[currentSize-1] = d;
        heapifyup(currentSize-1);
        currentSize++;
    }
}

void display() {
    for (int i = 0; i < currentSize; i++) {
        cout << heap[i] << "    ";
    }
}


};



int main () {

MinHeap h = MinHeap(10);
h.insert(5);
h.insert(10);
h.insert(2);
h.insert(21);
h.insert(1);

h.display();


return 0;
}