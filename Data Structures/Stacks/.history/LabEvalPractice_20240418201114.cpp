#include <iostream>
using namespace std;


class Node {
    public:
    int data;
    Node* next;

    Node(int data) {
        this -> data = data;
        this -> next = NULL;
}
void setData(int data) { this -> data = data; }
void setNext(Node* node) { this -> next = node; }
int getData() { return this -> data; }
Node* getNext() { return this -> next; }
};

class LinkedList {
    Node* Top;

    LinkedList() {
        Top = NULL;
    }
    
};




int main () {





return 0;
}