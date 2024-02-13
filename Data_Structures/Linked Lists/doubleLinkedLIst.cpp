#include <iostream>
using namespace std;



class Node
{
public:
    int Data;
    Node *next;
    Node *previous;
    
public:
    int getData()
    {
        return Data;
    }
    Node *getNext()
    {
        return next;
    }
    Node *getPrev() {
        return previous;
    }
    void setPrev(Node *n) {
        previous = n;
    }
    void setData(int data)
    {
        this->Data = data;
    }
    void setNext(Node *n)
    {
        this->next = n;
    }


    Node() {}

    Node(int Data)
    {
        this->Data = Data;
    }
    Node(int Data, Node *Next)
    {
        this->Data = Data;
        next = Next;
    }
};




//in a double linked list, we have 2 addresses instead of one address. one poinnter would point to the address of the next node, and we add another pointer which would point
//to the previous element of the doubly linked list
class DoublyList  {
    
public:
    Node *CurrentLocation;//this is current location
    DoublyList ()
    {
        CurrentLocation = NULL;
    }

    void PrintList()
    {
        Node *current = CurrentLocation;
        while (current != NULL)
        {
            cout << current->getData() << " ";
            current = current->getNext();
        }
        cout << endl;
    }
    


    void InsertNode(int data) {
        Node *newNode = new Node(data);
        newNode->setNext(NULL);
        newNode->setPrev(NULL);
    //if this is the first insertion
    if (!CurrentLocation) {
        CurrentLocation = newNode;
        return;
    }

    Node *current = CurrentLocation;

    while (current->getNext() != NULL) {

        current = current->getNext();
    }
    //now the last element is stored in current
    current->setNext(newNode);
    newNode->setPrev(current);
    }



    void DeleteNode(int data) {
    if (!CurrentLocation) {
        cout << "the list is empty" << endl;
        return;
    }
//if the header is the element to be deleted
    if (CurrentLocation->getData() == data) { 
        Node* temp = CurrentLocation;
        CurrentLocation = CurrentLocation->getNext();
        if(CurrentLocation)
        CurrentLocation->setPrev(NULL);
        delete temp;
        return;
    }
//finding the element that is before the required element which we want to delete
    Node *prev = CurrentLocation;
    while (prev && prev->getNext()->getData() != data) {
        prev = prev->getNext();
}
 // If the data is not found
    if (!prev->getNext()) {
        cout << "Element not found in the list." << endl;
        return;
    }

 Node *temp = prev->getNext();
    prev->setNext(prev->getNext()->getNext());
    if (temp->getNext()) 
        temp->getNext()->setPrev(prev);
    delete temp;
    }

//push prevdata ahead and add the new node you make with newdata in its location
    void addBetween(int prevData, int newData) {
        //if the list is empty
        Node *newNode = new Node(newData);
        newNode->setPrev(NULL);
        newNode->setNext(NULL);
        if(!CurrentLocation) {
            CurrentLocation = newNode;
        }

        if (CurrentLocation->getData() == prevData) {
            Node *temp = CurrentLocation;
            CurrentLocation = newNode;
            newNode->setNext(temp);
            temp->setPrev(newNode);
            return ;
        }
        //finding the element before the element that we need to push
        Node *prev = CurrentLocation;
        while (prev && prev->getNext()->getData() != prevData) {
            prev = prev->getNext();
        }


    if (!prev->getNext()) {
        cout << "Element not found in the list." << endl;
        delete newNode; 
        return;
    }
        newNode->setNext(prev->getNext());
        prev->getNext()->setPrev(newNode);
        newNode->setPrev(prev);
        prev->setNext(newNode);
    }



    void printAtIndex(int index) {
    int currentIndex = 0;
    Node *current = CurrentLocation;

    // Traverse the list until the desired index or until the end of the list
    while (current != nullptr && currentIndex < index) {
        current = current->getNext();
        currentIndex++;
    }

    // Check if the index is valid
    if (current == nullptr) {
        cout << "Index out of bounds." << endl;
    } else {
        cout << "Data at index " << index << ": " << current->getData() << endl;
    }
}
void printElementBehindIndex(int index) {
    // If index is less than or equal to 0, there is no element behind it
    if (index <= 0 || CurrentLocation == nullptr) {
        cout << "No element behind the provided index." << endl;
        return;
    }

    int currentIndex = 0;
    Node *current = CurrentLocation;

    // Traverse the list until the desired index or until the end of the list
    while (current != nullptr && currentIndex < index) {
        current = current->getNext();
        currentIndex++;
    }

    // Check if the index is valid
    if (current == nullptr) {
        cout << "Index out of bounds." << endl;
    } else {
        // Move back one step to get to the element behind the index
        current = current->getPrev();

        // Check if the previous node exists
        if (current == nullptr) {
            cout << "No element behind the provided index." << endl;
        } else {
            cout << "Element behind index " << index << ": " << current->getData() << endl;
        }
    }
}

void printBackwards() {
    if (!CurrentLocation) {
        cout << "List is empty." << endl;
        return;
    }

    Node *tail = CurrentLocation;
    while (tail->getNext() != nullptr) {
        tail = tail->getNext();
    }

    Node *current = tail;
    while (current != nullptr) {
        cout << current->getData() << " ";
        current = current->getPrev();
    }
    cout << endl;
}






};









int main () {

DoublyList  dll = DoublyList ();
cout << "Inserting 1 2 3 and 4 into the doubly linked list" << endl;
dll.InsertNode(1);
dll.InsertNode(2);
dll.InsertNode(3);
dll.InsertNode(4);
cout << "Printing the linked list after inserting" << endl;
dll.PrintList();
cout << "Deleting 1 from the list and then printing again" << endl;
dll.DeleteNode(1);
dll.PrintList();

system("pause");


}