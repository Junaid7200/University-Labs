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
    public:
    Node* Head;
    int size;
    int currentSize = 0;
    void setSize(int s) { this -> size = s; }
    int GetCurrentSize() {return currentSize;}

    LinkedList(int size) {
        Head = NULL;
        setSize(size);
    }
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
        else {
            return false;
        }
    }

    void insert(int data) {
        if (isFull()) {
            cout << "List is full" << endl;
            return;
        }
        Node* newNode = new Node(data);
        newNode->setNext(NULL);

        if (Head == NULL) {
            Head = newNode;
            currentSize++;
            return;
    }
    Node* current = Head;
    while (current -> getNext() != NULL) {
        current = current -> getNext();
    }
    current -> setNext(newNode);
    currentSize++;
    }
    void Delete() {
    if (isEmpty()) {
        cout << "List is empty" << endl;
        return;
    }
    if (Head->getNext() == nullptr) {
        delete Head;
        Head = nullptr;
        currentSize--;
        return;
    }
    Node* prev = nullptr;
    Node* current = Head;
    while (current->getNext() != nullptr) {
        prev = current;
        current = current->getNext();
    }
    if (prev != nullptr) {
        delete current;
        prev->setNext(nullptr);
    } else {
        delete current;
        Head = nullptr;
    }
    currentSize--;
}

    void displayBackwards(Node* current) {
    if (current == NULL) {
        return;
    }
    // Recursively call displayBackwards for the next node
    displayBackwards(current->getNext());
    // Print the data of the current node
    cout << current->getData() << " ";
}

// Call displayBackwards from main
void displayBackwards() {
    if (Head == NULL) {
        cout << "List is empty" << endl;
        return;
    }
    displayBackwards(Head);
    cout << endl;
}


};




int main () {

    LinkedList l1 = LinkedList(5);
    l1.insert(10);
    l1.insert(20);
    l1.insert(30);
    l1.insert(40);
    l1.insert(50);
    l1.displayBackwards();
    cout << l1.GetCurrentSize() << endl;
    l1.Delete();
    l1.displayBackwards();
    cout << l1.GetCurrentSize() << endl;
    //l1.insert(30);
    l1.insert(40);
    l1.displayBackwards();
    cout << l1.GetCurrentSize() << endl;
    //l1.displayBackwards();






return 0;
}