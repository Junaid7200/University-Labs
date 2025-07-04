#include <iostream>
#include <string>
using namespace std;


class Node
{
public:
    int data;
    Node *next;
    Node *previous;

    Node(int data)
    {
        this->data = data;
        next = NULL;
        previous = NULL;
    }
    
};

class DoublyList
{
public:
    Node *Head;

    DoublyList()
    {
        Head = NULL;
    }



 void printBackwards()
    {
        if (!Head)
        {
            cout << "stack is empty." << endl;
            return;
        }

        Node *tail = Head;
        while (tail->next != NULL)
        {
            tail = tail->next;
        }

        Node *current = tail;
        while (current != NULL)
        {
            cout << current->data << endl;
            current = current->previous;
        }
        cout << endl;
    }

    void InsertNode(int data)
    {
        Node *newNode = new Node(data);
        if (!Head)
        {
            Head = newNode;
            return;
        }
        Node *current = Head;
        while (current->next)
        {
            current = current->next;
        }
        current->next = newNode;
        newNode->previous = current;
    }

    void DeleteLastNode()
    {
        if (!Head)
        {
            cout << "The list is empty." << endl;
            return;
        }
        Node *current = Head;
        while (current->next)
        {
            current = current->next;
        }
        int data = current->data;
        if (current->previous)
        {
            current->previous->next = NULL;
        }
        else
        {
            Head = NULL;
        }
        delete current;
    }
};

class Stack
{
private:
    DoublyList list;

public:


 void Display()
    {
        list.printBackwards();
    }
    void Push(int data)
    {
        list.InsertNode(data);
    }

    void Pop()
    {
        list.DeleteLastNode();
    }

    int Top()
    {
        Node *current = list.Head;
        if (!current)
        {
            cerr << "Stack is empty." << endl;
            return -1;
        }
        while (current->next)
        {
            current = current->next;
        }
        return current->data;
    }

    bool IsEmpty()
    {
        return list.Head == NULL;
    }
};


int main () {
    Stack stk;     
    stk.Push(100);  stk.Push(200); stk.Push(300); stk.Push(400); stk.Push(500);     
    stk.Display();     
    cout << "\nPoping..\n";     
    stk.Pop();     
    stk.Display();     
    system("pause"); 
}