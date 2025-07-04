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

class Queue {
   QNode *front, *rear;
    Queue() { front = rear = NULL; }

    void EnQueue (int data) {// adds a node at the end of the queue, after rear, also moves rear one step forward

    QNode* newNode = new QNode(data);

    if ( rear == NULL) {
        front = rear = newNode;
    }
    }

};

int main () {





return 0;
}