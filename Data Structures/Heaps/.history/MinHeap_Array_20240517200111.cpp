// Min heaps have one main property, the root is less then the children of the root. other then that, since we are doing them with arrays.
// so we would basically have 1 element which would be the parent, and the next 2 elements would be the children of that parent, and so on
// since that rule is not ganna change, we can use formulas to find the indexes od the parent or child etc like we have below in the heapify methods

#include <iostream>

using namespace std;

class MinHeap {
private:

    int *heap; // dynamic array
    int capacity;   // the max amount of elements we can insert into the heap
    int currentSize;    // the current number of elements in the heap currently

    // when we insert a new node, it is inserted as a child, so we have to move upwards in the tree, or backwards in the array i guess, to make sure
    // the heap property is still being met, which is why we call this method when ever we insert a value into the heap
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

    // in a heap, normally, we only delete the top element, which is the Min. when we delete it, we have to make sure that all the values
    // below in the tree, or all the values in front of the zeroth index, all meet the heap condition
    // so we call this method in the deleteMin or extractMin method
    void heapifyDown(int index) {
        int smallestIndex = index;
        int leftChildIndex = 2 * index + 1;
        int rightChildIndex = 2 * index + 2;

        if (leftChildIndex < currentSize && heap[leftChildIndex] < heap[smallestIndex]) {
            smallestIndex = leftChildIndex;
        }

        if (rightChildIndex < currentSize && heap[rightChildIndex] < heap[smallestIndex]) {
            smallestIndex = rightChildIndex;
        }

        if (smallestIndex != index) {
            swap(heap[index], heap[smallestIndex]); //built in method that swaps the 2 values provided, no need to use a temp variable
            heapifyDown(smallestIndex);
        }
    }

public:
    MinHeap(int cap) {
        capacity = cap;
        heap = new int[capacity];
        currentSize = 0;
    }

    // simple array insertion and then call the heapifyUp method that would go up from the last index and make sure everything is good
    void insert(int val) {
        if (currentSize == capacity) {
            cout << "Heap is full. Cannot insert more elements." << endl;
            return;
        }
        heap[currentSize++] = val;
        heapifyUp(currentSize - 1);
    }

    // simple array deletion, but we only delete the first element as in the min value. and we call the heapifydown method to make sure
    // it all moves perfectly downwards
    int deleteMin() {
        if (currentSize == 0) {
            cout << "Heap is empty. Cannot delete minimum element." << endl;
            return -1; // Or any sentinel value indicating heap is empty
        }

        int minVal = heap[0];
        heap[0] = heap[--currentSize];
        heapifyDown(0);
        return minVal;
    }

      // a simple method that will delete the value at the provided index and then heapify the tree
    void deleteAtIndex(int index) {
        if (index < 0 || index >= currentSize) {
            cout << "Index out of range." << endl;
            return;
        }

        if (index == currentSize - 1) {
            // If deleting the last element, simply decrease the size and boom
            currentSize--;
            return;
        }

        // Replace the element at the given index with the last element, kinda the same logic as delete Min
        heap[index] = heap[currentSize - 1];
        currentSize--;

        // Restore the heap property by heapifying in both directions
        heapifyDown(index);
        heapifyUp(index);
    }

    int getMin() {
        return heap[0];
    } 
    int getMax() {
        int temp = heap[0];
        for (int i = 0; i < currentSize; i++) {
            if (temp < heap[i]) {
                temp = heap[i];
            }
        }
        return temp;
    }

    void displayHeap () {
        for (int i = 0; i < currentSize; i++) {
            cout << heap[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    MinHeap minHeap(10);
    minHeap.insert(2);
    minHeap.insert(15);
    minHeap.insert(1);
    minHeap.insert(3);
    minHeap.insert(4);
    minHeap.insert(5);
    minHeap.insert(6);
    minHeap.insert(20);
    minHeap.insert(12);
    minHeap.insert(13);


    minHeap.displayHeap();
    minHeap.deleteAtIndex(5);
    minHeap.deleteAtIndex(7);
    minHeap.displayHeap();

    cout << "Minimum: " << minHeap.getMin() << endl;
    cout << "Maximum: " << minHeap.getMin() << endl;

    return 0;
}
