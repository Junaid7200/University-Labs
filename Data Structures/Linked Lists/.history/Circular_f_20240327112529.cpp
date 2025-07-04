#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node *next;
    Node *prev;
public:
    int getData() {
        return data;
    }
    Node *getNext() {
        return next;
    }
    Node *getPrev() {
        return prev;
    }
    void setPrev(Node *n) {
        this->prev = n;
    }
    void setData(int data) {
        this->data = data;
    }
    void setNext(Node *n) {
        this->next = n;
    }
    Node() {}
    Node(int Data) {
        data = Data;
    }
    Node(int Data, Node *Next) {
        data = Data;
        next = Next;
    }
};

class CircularLinkedList {
public:
    Node* head;

    CircularLinkedList() {
        head = nullptr;
    }

    void print() {
        if (head == nullptr) {
            cout << "List is empty" << endl;
            return;
        }
        Node* current = head;
        do {
            cout << current->data << " ";
            current = current->next;
        } while (current != head);
        cout << endl;
    }

    void insert(int data) {
        Node *newNode = new Node(data);
        newNode->setNext(nullptr);
        newNode->setPrev(nullptr);
        if (head == nullptr) {
            head = newNode;
            newNode->next = head;
            newNode->prev = head;
        } else {
            Node* temp = head;
            while (temp->next != head) {
                temp = temp->next;
            }
            temp->next = newNode;
            newNode->setPrev(temp);
            newNode->next = head;
            head->setPrev(newNode);
        }
    }

    void deleteNode(int data) {
        if (!head) {
            cout << "The list is empty" << endl;
            return;
        }
        Node *temp = head;
        if (temp->getData() == data) { 
            head = temp->getNext();
            if(head)
                head->setPrev(temp->getPrev());
            temp->getPrev()->setNext(head);
            delete temp;
            return;
        }
        Node *prev = head;
        while (prev && prev->getNext()->getData() != data) {
            prev = prev->getNext();
        }
        if (!prev || prev->getNext() == head) {
            cout << "Element not found in the list." << endl;
            return;
        }
        Node *temp2 = prev->getNext();
        prev->setNext(prev->getNext()->getNext());
        if (prev->getNext()) 
            prev->getNext()->setPrev(prev);
        delete temp2;
    }

    void josephusProblem(int n) {
        if (!head) {
            cout << "The list is empty" << endl;
            return;
        }
        Node* prev = head;
        Node* current = head;
        while (current->next != current) {
            for (int i = 0; i < n; i++) {
                prev = current;
                current = current->next;
            }
            Node* temp = prev;
            deleteNode(temp->getData());
        }
        cout << "The only remaining number in the linked list is: " << current->data << endl;
    }
};

int main () {
    CircularLinkedList list;
    list.insert(1);
    list.insert(2);
    list.insert(3);
    list.insert(4);
    list.insert(5);
    list.print();
    list.josephusProblem(3);
    return 0;
}
