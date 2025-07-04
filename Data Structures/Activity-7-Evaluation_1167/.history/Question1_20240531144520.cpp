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
    int parent = (index - 1) / 2;
    if (heap[parent] > heap[index]) {
        Swap(heap[parent], heap[index]);
        index = parent;
    }
    else {
        break;
    }
}
}

void heapifydown (int index) {
    int smallest = index;
    int left = (index * 2) + 1;
    int right = (index * 2) + 2;

    if (left < currentSize && heap[left] < heap[smallest]) {
        smallest = left;
    }

    if (right < currentSize && heap[right] < heap[smallest]) {
        smallest = right;
    }

    if (smallest != index) {
        Swap(heap[smallest], heap[index]);
        heapifydown(smallest);
    }
}

void insert (int d) {
    if (currentSize == 0) {
        heap[0] = d;
        currentSize++;
        return;
    }
    else {
        heap[currentSize++] = d;
        heapifyup(currentSize-1);
    }
}

void display() {
    for (int i = 0; i < currentSize; i++) {
        cout << heap[i] << "    ";
    }
}


void getMin() {
    cout << endl;
    cout << "The smallest value in the entire heap is: " << heap[0] << endl;
}



void extractMin() {
    if (currentSize == 0) {
        cout << "nothing to delete" << endl;
        return;
    }
    else {
        heap[0] == heap[currentSize];
        heapifydown(0);
        currentSize--;
    }
}



};




int main () {


int array[5] = {10, 22, 3, 4, 53};
MinHeap h = MinHeap(10);

cout << "The original values stored in the array are as follows" << endl;
for (int i = 0; i < 5; i++) {
    cout << array[i] << "   ";
}


cout << endl;
cout << "The values after heap creation and insertion are as follows" << endl;
for (int i = 0; i < 5; i++) {
    h.insert(array[i]);
}


h.display();

h.getMin();

h.extractMin();
h.display();


return 0;
}