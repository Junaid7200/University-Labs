// this is code for a queue using arrays, using that circular queue formula so we avoid that error sir Salman tabled about in class
// Enqueue inserts a node at the end of the queue
// Dequeue deletes the first node from the queue, as in the node that was inserted sab se pehle. the head basically

// for arrays, we would need a const size and then an isfull kinda function to check the size
// lets say we Enqueue 5 numbers into the queue that has size = 5. so 100 200 300 400 500. 100 is known as the front, that is what we wanna delete when we dequeue
// 500 is called the rear, the pointer part of 500 needs to point towards the new node when we insert (Enqueue) if we are using linked lists but here it is arrays so just insert simply
// keep in mind that in array based queues, front and rear are the indexes, 0 and the max index respectively
// in linked lists, front and rear are both node pointers, the head and tail respectively

// the following is sir salman's circular array method: 
// the enqueue formula is rear = (rear + 1) % size, provided that we are not inserting the first element (front and rear would simply be equal to each other if it is the first element)
// the dequeue formula is front = (front + 1) % size, provided that we are not deleting the last element (front and rear would simply be equal to each other if it is the last element)
// initially, front = rear = -1

// let's enqueue:
// enq(100): front = 0, rear = 0    // rear = (-1 + 1) % 5 = 0 // this formula is in the else case so won't be used in first insertion
// enq(200): front = 0, rear = 1    // rear = (0 + 1) % 5 = 1
// enq(300): front = 0, rear = 2    // rear = (1 + 1) % 5 = 2
// enq(400): front = 0, rear = 3    // rear = (2 + 1) % 5 = 3
// enq(500): front = 0, rear = 4    // rear = (3 + 1) % 5 = 4

// after enqueues, we have the following:
// front = 0, rear = 4 // 5 is total size of the array  // the array is, a = {100, 200, 300, 400, 500}

// now, let's dequeue
// front = 1, Rear = 4  // front = (0 + 1) % 5 = 1
// front = 2, Rear = 4  // front = (1 + 1) % 5 = 2 
// front = 3, Rear = 4  // front = (2 + 1) % 5 = 3
// now our array is a = {empty, empty, empty, 400, 500} // btw, the first indexes are not actually empty, they still have the value but they are simply out of range now since we over rid front and front is 3 so index 0 1 2 are out of range now


// let's enqueue again
// enq(600): front = 3, rear = 0    // rear = (4 + 1) % 5 = 0
// enq(700): front = 3, rear = 1    // rear = (0 + 1) % 5 = 1
// enq(800): front = 3, rear = 2    // rear = (1 + 1) % 5 = 2
// enq(900): front = 3, rear = 3    // rear = (2 + 1) % 5 = 2   // front and rear would become equal if this is executed, that is the condition for IsFull so that exception would be thrown
// so now, after enqueue again, our array is a = {600, 700, 800, 400, 500}

// now, in our print method, we gotta use the condition front != rear and start printing from front so we print 400 500 600 700 800 instead of directly printing the array
// so, if i = front and while (i != rear) then we would go from index 3 to 4 and then 0 1 and 2. we would use the formula again here too, the (i + 1) % size thing







// front = 3, Rear = 4  // front = (3 + 1) % 5 = 4  // now front is equal to rear here which is the condition for IsFull so that exception would be thrown



#include <iostream>
using namespace std;

const int MAX_SIZE = 5; // since arrays are static, we gotta give a constant value here for the array size

class ArrayQueue {
private:
    int arr[MAX_SIZE];
    int front, rear;
public:
    ArrayQueue() {
        front = -1;
        rear = -1;
    }

    bool isEmpty() {
        return front == -1; // thats a double equal, not assignment operator
    }

    bool isFull() {
        return (rear + 1) % MAX_SIZE == front;  // lets say we got 1 2 3 4 as a queue with front 1 and rear 4, so (rear + 1) would be 5, and then % MAX_SIZE would be 
    }

    void Enqueue(int data) {
        if (isFull()) {
            cout << "Queue is full. Cannot enqueue." << endl;
            return;
        }
        if (isEmpty()) {
            front = rear = 0;   // both rear and front are set to zero, the first element of the array basically, now front should remain here while we move rear forward with each insertion
        } 
        else {
            rear = (rear + 1) % MAX_SIZE;// now for the second insertion, rear would be 0, rear + 1 would be 1, then 1 % MAX_SIZE would be 1 (MAX_SIZE is 100 btw), and then next insertion would be 2, then 3, then 4 and so on
        }
        arr[rear] = data;   // after getting the index for rear, insert the argument data at the end of the array, which is rear basically
    }

    void Dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty. Cannot dequeue." << endl;
            return;
        }
        if (front == rear) {
            front = rear = -1;  // if front and rear are equal then there is only one element in our queue, so just set both to -1 again if we delete that one element
        } 
        else {
            front = (front + 1) % MAX_SIZE; // here, we would make front point towards the next element basically, since the initial front would be deleted of course, 
        }
    }

    int GetFront() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return -1; // Or throw an exception
        }
        return arr[front];  // the value at the 
    }

    void PrintQueue() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        int i = front;
        while (i != rear) {
            cout << arr[i] << " ";
            i = (i + 1) % MAX_SIZE;
        }
        cout << arr[rear] << endl;
    }
};

int main() {
    ArrayQueue queue;
    queue.PrintQueue();

    queue.Enqueue(100);
    queue.PrintQueue();

    queue.Enqueue(200);
    queue.PrintQueue();

    queue.Enqueue(300);
    queue.PrintQueue();

    queue.Enqueue(400);
    queue.PrintQueue();
    
    queue.Enqueue(500);
    queue.PrintQueue();
    cout << "The Front element is " << queue.GetFront() << endl;
    queue.Dequeue();
    queue.Dequeue();
    queue.Dequeue();
    cout << "The Front element is " << queue.GetFront() << endl;



    queue.Enqueue(600);
    queue.PrintQueue();
    
    queue.Enqueue(700);
    queue.PrintQueue();


    queue.Enqueue(800);
    queue.PrintQueue();
    
    queue.Enqueue(900);
    queue.PrintQueue();
    
    queue.Enqueue(1000);
    queue.PrintQueue();
    
    queue.Enqueue(1100);
    queue.PrintQueue();

    cout << "The Front element is " << queue.GetFront() << endl;
    cout << 0 % 5 << endl;


//     queue.Dequeue();
//     queue.PrintQueue();

//     queue.Dequeue();
//     queue.PrintQueue();


// cout << 1 %  100 << endl;
// cout << 2 %  100 << endl;
// cout << 3 %  100 << endl;



    // Messing around 
    //(4 + 1) % 100 == 0;
    return 0;
}
