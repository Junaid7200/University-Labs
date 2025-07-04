#include <iostream>
using namespace std;


class QNode {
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
    QNode* front, rear;

    Queue () {
        front = read = NULL;
    }

};

int main () {





return 0;
}