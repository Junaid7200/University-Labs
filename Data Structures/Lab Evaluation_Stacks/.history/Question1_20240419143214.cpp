#include <iostream>
#include <cmath>
#include <string>
#include <algorithm>

using namespace std;

class Node {
    public:
    int data;
    Node* next;

    Node(int data) {
        this->data = data;
        this->next = NULL;
    }
    Node() {
        next = NULL;
    }
    void setData(int data) {this -> data = data; }
    void setNext (Node* node) {this -> next = node; }
    int getData() {return data; }
    Node* getNext() {return next; }


};

class LinkedList {
    public:
    Node* Head;
    int size;
    int currentSize;

LinkedList(int s) {
    size = s;
    Head = NULL;
}
LinkedList() {}
bool isFull() {
    if (currentSize == size) {
        return true;
    }
    else {
        return false;
    }
}
bool isEmpty() {
    if (Head == NULL) {
        return true;
    }
    else return false;
} 
void insert(int data) {
    if (isFull()) {
        cout << "The stack is full" << endl;
        return;
    }
    else {
        Node* newNode = new Node(data);
        newNode->setNext(Head);
        Head = newNode;
        currentSize++;
        return;
    }
}

    void Delete() {
        if (isEmpty()) {
            cout << "The stack is empty" << endl;
            return;
        }
        else {
            Node* temp = Head;
            Head = Head->getNext();
            currentSize--;
            delete temp;
            return;
        }
    }
    int top() {
        return Head->getData();
    }
    void displayBackwards() {
        Node* temp = Head;
        while (temp != NULL) {
            cout << temp->getData() << endl;
            temp = temp->getNext();
        }
        cout << endl;
    }

};

class Stack {
    public:
    LinkedList l1;

    Stack (int size) {
        l1 = LinkedList(size);
    }
    Stack () {}

    void push(int data) {
        l1.insert(data);
    }
    void pop() {
        l1.Delete();
    }
    int Top () {
        return l1.top();
    }
    bool isEmpty() {
        l1.isEmpty();
    }

};

void decimalToBinary (int decimal) {
    int dec = decimal;
    Stack stacker = Stack(5);
    string binary = "";

    if ( decimal == 0) {
        cout << "0" << endl;
        return;
    }
    else {
        while (decimal > 0) {
            int remainder = decimal % 2;
            stacker.push(remainder);
            decimal /= 2;
        }
    }

    while (!stacker.isEmpty()) {
        binary += to_string(stacker.Top());
        stacker.pop();
    }

    cout << "The provided decimal value: " << dec << endl;
    cout << "The binary of the decimal value: " << binary << endl;


}


int main () {

decimalToBinary(15);
decimalToBinary(12);
decimalToBinary(8);
decimalToBinary(10);




return 0;
}