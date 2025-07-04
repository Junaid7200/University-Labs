#include <iostream>
#include <string>
using namespace std;


class INTNode
{
public:
    int data;
    INTNode *next;
    INTNode *previous;

    INTNode(int data)
    {
        this->data = data;
        next = NULL;
        previous = NULL;
    }
};

class INTDoublyList
{
public:
    INTNode *Head;

    INTDoublyList()
    {
        Head = NULL;
    }

    void InsertNode(int data)
    {
        INTNode *newNode = new INTNode(data);
        if (!Head)
        {
            Head = newNode;
            return;
        }
        INTNode *current = Head;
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
        INTNode *current = Head;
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

class INTStack
{
private:
    INTDoublyList list;

public:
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
        INTNode *current = list.Head;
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
