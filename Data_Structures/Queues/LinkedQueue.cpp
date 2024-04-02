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
    size--;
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

LinkedQueue lst;     

int choice = 0;
while (true) {
    cout << "1.Insert Element into Queue (Press 1) \n2.Delete element from queue (Press 2) \n3.Display the queue (Press 3) \n4.Exit(Press 4) \n";
    cin >> choice;
    if (choice == 1) {
        int n;
        cout << "Enter the element to be inserted: ";
        cin >> n;
        lst.Enqueue(n);
        cout << "Enqueued successfully";

    }
    else if (choice == 2) {
        lst.Dequeue();
        cout << "Dequeued successfully";
    }
    else if (choice == 3) {
        lst.PrintQueue();
    }
    else if (choice == 4) {
        break;
    }
    else {
        cout << "Invalid input";
        continue;
    }
}
    system("pause");
return 0;
}