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
   QNode *front, *rear;
    int size = 0;
    int getSize () {return size; }
    LinkedQueue() { front = rear = NULL; }
    int returnFront() {
        return front->getData();
    }
        int returnRear() {
        return rear->getData();
    }

    void EnQueue (int data) {// adds a node at the end of the queue, after rear, also moves rear one step forward

    QNode* newNode = new QNode(data);

    if ( rear == NULL) {// if the entire queue is empty then the new node would be both rear and front
        front = rear = newNode;
        size++;
        return;
    }

    //if it's not the first then simply add new node after rear and then make that new node the new rear
    rear -> setNext(newNode);
    rear = newNode;
    size++;
    }

    void DeQueue() {// removes the front of the queue basically
    if (front == NULL) {
        return;
    }

    QNode* temp = front;
    front = front->getNext();


    if (front == NULL) {
        rear = NULL;
    }
    delete temp;
    }


    void display () {
        QNode* temp = front;
        while (temp != NULL) {
            cout << temp->getData() << " ";
            temp = temp->getNext();
    }
    cout << endl;
    }

};

int main () {

LinkedQueue que =  LinkedQueue();
que.EnQueue(10);
que.EnQueue(20);
que.EnQueue(30);
que.EnQueue(40);
cout << que.getSize() << endl;
cout << que.returnFront() << endl;
cout << que.returnRear() << endl;
que.display();
que.DeQueue();
que.display();




return 0;
}