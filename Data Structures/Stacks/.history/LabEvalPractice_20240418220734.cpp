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
 // Insert a new node with the given value at the beginning of the list
    void insert(int value) {
        Node* newNode = new Node(value);
        newNode->next = Head;
        Head = newNode;
        currentSize++;
    }

    // Delete the first occurrence of a node with the given value
    void Delete(int value) {
        if (Head == nullptr)
            return;

        if (Head->data == value) {
            Node* temp = Head;
            Head = Head->next;
            delete temp;
            currentSize--;
            return;
        }

        Node* current = Head;
        while (current->next != nullptr) {
            if (current->next->data == value) {
                Node* temp = current->next;
                current->next = current->next->next;
                currentSize--;
                delete temp;
                return;
            }
            current = current->next;
        }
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