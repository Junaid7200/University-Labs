// there are several other types of queues
// we got a deque, it allows insertion and deletion of elements at both ends, so simply use a doubly linked list and yeah
#include <iostream>
using namespace std;

// Node structure for a deque
class Node {
public:
    int data;
    Node* next;
    Node* prev;

    Node(int d) : data(d), next(nullptr), prev(nullptr) {}
};

// Double-ended queue (deque) implemented using a doubly linked list
class DequeLinkedList {
private:
    Node* front;
    Node* rear;

public:
    // Constructor
    DequeLinkedList() : front(nullptr), rear(nullptr) {}

    // Destructor to deallocate memory
    ~DequeLinkedList() {
        while (front != nullptr) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
    }

    // Check if the deque is empty
    bool isEmpty() {
        return front == nullptr;
    }

    // Insert element at the front of the deque
    void insertFront(int data) {
        Node* newNode = new Node(data);
        if (isEmpty()) {
            front = rear = newNode;
        } else {// basically, the head is the new node and the previous head is moved forward
            newNode->next = front;
            front->prev = newNode;
            front = newNode;
        }
    }

    // Insert element at the rear of the deque
    void insertRear(int data) {// simply inserting at the end of the list
        Node* newNode = new Node(data);
        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            newNode->prev = rear;
            rear = newNode;
        }
    }

    // Remove element from the front of the deque
    void deleteFront() {
        if (isEmpty()) {
            cout << "Deque is empty. Cannot delete from front." << endl;
            return;
        }
        Node* temp = front;
        if (front == rear) {
            front = rear = nullptr;
        } else {// delete the head and make the next node the new head
            front = front->next;
            front->prev = nullptr;
        }
        delete temp;
    }

    // Remove element from the rear of the deque
    void deleteRear() {
        if (isEmpty()) {
            cout << "Deque is empty. Cannot delete from rear." << endl;
            return;
        }
        Node* temp = rear;
        if (front == rear) {
            front = rear = nullptr;
        } else {// delete the last node of the list
            rear = rear->prev;
            rear->next = nullptr;
        }
        delete temp;
    }

    // Display the elements of the deque
    void display() {
        if (isEmpty()) {
            cout << "Deque is empty." << endl;
            return;
        }
        Node* temp = front;
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

// Main function
int main() {
    DequeLinkedList deque;
    deque.insertFront(10);
    deque.insertFront(20);
    deque.insertRear(30);
    deque.insertRear(40);

    deque.display(); // Output: 20 10 30 40

    deque.deleteFront();
    deque.deleteRear();

    deque.display(); // Output: 10 30

    return 0;
}
