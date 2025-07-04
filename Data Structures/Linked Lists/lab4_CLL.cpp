#include <iostream>
using namespace std;


class node
{
public:
    int data;
    node *next;
    node *prev;
public:
    int getData()
    {
        return data;
    }
    node *getNext()
    {
        return next;
    }
    node *getPrev() {
        return prev;
    }
    void SetPrev(node *n) {
        this->prev = n;
    }
    void setData(int data)
    {
        this->data = data;
    }
    void setNext(node *n)
    {
        this->next = n;
    }
    node() {}

    node(int Data)
    {
        data = Data;
    }
    node(int Data, node *Next)
    {
        data = Data;
        next = Next;
    }
};



class  circularLinkedList{
    public:
    node* head;

    circularLinkedList() {
        head = NULL;
    }



void print() {
        if (head == nullptr) {
            cout << "List is empty" << endl;
            return;
        }
        node* current = head;
        do {
            cout << current->data << " ";
            current = current->next;
        } while (current != head);
        cout << endl;
    }
    void insert(int data) {

        node *newNode = new node(data);
        newNode->setNext(NULL);
        newNode->SetPrev(NULL);
        //if this is the first node to be inserted into the linked list, the doubly circular linked list i mean
        if (head == NULL) {
            head = newNode;
            newNode->next = head;//it is pointing to itself
            newNode->prev = head;
        } 
        else {
            node* temp = head;//use temp to iterate through the list to find the last element
            while (temp->next != head) {
                temp = temp->next;//found the last element of the list
            }
            temp->next = newNode;//make sure the last element points towards the new element that we just inserted
            newNode->SetPrev(temp);
            newNode->next = head;//make sure that our new element that we just inserted points back to the head, hence the new element is the tail
            head->SetPrev(newNode);

        }
    }

    void DeleteNode(int data) {
    if (!head) {
        cout << "the list is empty" << endl;
        return;
    }
    
//if the header is the element to be deleted
    node *temp = head;// 1 is head supposedly
    if (temp->getData() == data) { 
        head = temp->getNext();// now 2 is head now
        if(head)//if 2 exists then the prev pointer of 2 should point to the end of the list
        head->SetPrev(temp->getPrev());
        temp->getPrev()->setNext(head);
        delete temp;
        return;
    }
//finding the element that is before the required element which we want to delete, in case the deletion is not of the head element
    node *prev = head;
    while (prev && prev->getNext()->getData() != data) {
        prev = prev->getNext();//prev is the element right behind the element that is to be deleted
}
 // If the data is not found
if (!prev || prev->getNext() == head) {
    cout << "Element not found in the list." << endl;
    return;
}

 node *temp2 = prev->getNext();
    prev->setNext(prev->getNext()->getNext());
    if (prev->getNext()) 
        prev->getNext()->SetPrev(prev);
    delete temp2;
    }

    void josephusProblem(int n, circularLinkedList list) {
        node* prev = head;//make two nodes, prev and current, use current like usual to iterate through the list, prev will be the nth element of the list
        node* current = head;
        while (current->next != current) {//the loop should iterate as long as onr node does not start to point to itself
            //using for loop to find the nth element so we can delete it
            for (int i = 0; i < n; i++) {
                prev = current;//so lets say we have 1 2 3 and 4 and the user entered 3. in first iteration of the for loop then, we would get 2 in prev and 3 in current and we would
                //then delete current and keep going like that basically
                current = current->next;//3 is here and 2 is in prev
            }
            //eliminate the nth person, as in eliminate 3 here
            node* temp = prev;//store 3 in temp and delete temp, and keep using current as the while loop counter
            list.DeleteNode(temp->getData());
        }
        cout << "The only remaining number in the linked list is : " << current->data << endl;
    }
};



int main () {

circularLinkedList c1 = circularLinkedList();
cout << "created a doubly circular linked list and inserted 1 2 3 4 and 5" <<endl;
c1.insert(1);
c1.insert(2);
c1.insert(3);
c1.insert(4);
c1.insert(5);
cout<< "printing the elements of the list"  << endl;
c1.print();
cout << "=========================================================================" << endl;
cout << "Executing the Josephus Problem on the linked list with 3 as the argument" << endl;
c1.josephusProblem(3, c1);


system("pause");

return 0;
}