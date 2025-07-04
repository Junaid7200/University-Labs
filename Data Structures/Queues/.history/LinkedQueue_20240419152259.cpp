//Queue using linked lists
#include <iostream>
using namespace std;


class QNode {
    public:
    int data;
    QNode* next;
    QNode(int d)
    {
        data = d;
        next = NULL;
    }
    void setData(int data) {this -> data = data;}
    int getData() {return data;}
    void setNext (QNode* node) {this -> next = node;}
    QNode* getNext() {return next;}
};

class LinkedQueue {
    public:
   QNode *Front, *Rear;
    int size = 0;
    int getSize () {return size; }
    LinkedQueue() { Front = Rear = NULL; }
    int GetFront() {
        return Front->getData();
    }
        int returnRear() {
        return Rear->getData();
    }
    bool isEmpty() {
        if (Front == NULL) {
            return true;
        }
        else return false;
    }
    void Enqueue (int data) {// adds a node at the end of the queue, after Rear, also moves Rear one step forward

    QNode* newNode = new QNode(data);

    if ( Rear == NULL) {// if the entire queue is empty then the new node would be both Rear and Front
        Front = Rear = newNode;
        size++;
        return;
    }

    //if it's not the first then simply add new node after Rear and then make that new node the new Rear
    Rear -> setNext(newNode);
    Rear = newNode;
    size++;
    }

    void Dequeue() {// removes the Front of the queue basically
    if (Front == NULL) {
        return;
    }

    QNode* temp = Front;
    Front = Front->getNext();


    if (Front == NULL) {
        Rear = NULL;
    }
    delete temp;
    }


    void PrintQueue () {
        QNode* temp = Front;
        while (temp != NULL) {
            cout << temp->getData() << " ";
            temp = temp->getNext();
    }
    cout << endl;
    }

};

int main () {

LinkedQueue que =  LinkedQueue();
que.Enqueue(10);
que.Enqueue(20);
que.Enqueue(30);
que.Enqueue(40);
cout << que.getSize() << endl;
cout << que.GetFront() << endl;
cout << que.returnRear() << endl;
que.PrintQueue();
que.Dequeue();
que.PrintQueue();




return 0;
}