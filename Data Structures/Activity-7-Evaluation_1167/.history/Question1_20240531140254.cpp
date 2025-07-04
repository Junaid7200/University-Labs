#include <iostream>
using namespace std;

class MinHeap
{
public:
    int capacity;
    int currentSize;
    int *heap;

    MinHeap(int capacity)
    {
        this->capacity = capacity;
        heap = new int[capacity];
        currentSize = 0;
    }

    void Swap(int &parent, int &child)
    {
        int temp = parent;
        parent = child;
        child = temp;
    }

    void heapifyup(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (heap[index] < heap[parent])
            {
                Swap(heap[index], heap[parent]);
                index = parent;
            }
            else
            {
                break;
            }
        }
    }

    void heapifyDown(int index)
    {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < currentSize && heap[left] < heap[smallest])
        {
            smallest = left;
        }

        if (right < currentSize && heap[right] < heap[smallest])
        {
            smallest = right;
        }

        if (smallest != index)
        {
            Swap(heap[index], heap[smallest]);
            heapifyDown(smallest);
        }
    }

    void Insert(int n)
    {
        if (currentSize == capacity)
        {
            cout << "Overflow" << endl;
            return;
        }
        else
        {
            heap[currentSize++] = n;
            heapifyup(currentSize - 1);
        }
    }

    void DeleteMin()
    {
        if (currentSize == 0)
        {
            cout << "Underflow" << endl;
            return;
        }
        else if (currentSize == 1)
        {
            currentSize = 0;
            cout << "There was only one element in the heap which has been deleted, the element was: " << heap[0] << endl;
            return;
        }
        else
        {
            cout << "The minimum value that was deleted was: " << heap[0] << endl;
            heap[0] = heap[currentSize - 1];
            heapifyDown(0);
            currentSize--;
        }
    }

    void display()
    {
        for (int i = 0; i < currentSize; i++)
        {
            cout << heap[i] << " ";
        }
    }
};

int main()
{

    MinHeap h1 = MinHeap(10);
    h1.Insert(5);
    h1.Insert(10);
    h1.Insert(1);
    h1.Insert(15);
    h1.Insert(3);
    h1.Insert(11);
    h1.Insert(25);

    h1.DeleteMin();
    h1.DeleteMin();

    h1.display();

    return 0;
}