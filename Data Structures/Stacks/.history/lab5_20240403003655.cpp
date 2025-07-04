#include <iostream>
#include <string>
using namespace std;

/* We have two types of stacks, static staacks and dynamic stackss. static stacks use arrays and dynamic stacks use linked lists.
the following is code for static stacks, according to slide No 5*/

const int STACKSIZE = 10; // the size of the stack is hardcoded here, will use this to make the array

class Stack
{
public:
    int StackArray[STACKSIZE];
    int Top; 

    Stack()
    { // default constructor
        Top = -1;
    }
    bool IsEmpty()
    { // this method simply checks if the stack is empty or not
        if (Top == -1)
        {
            return true;
        }
        else
            return false;
    }
    bool IsFull()
    {                             
        if (Top == STACKSIZE - 1) 
        {
            return true;
        }
        else
            return false;
    }

    void Push(int data)
    { // this is the insertion method for a stack, it's called push
        if (IsFull() == true)
        {
            cout << "The stack is full so there is no space for new elements, sorry to disappoint mate" << endl;
            return;
        }
        else
        { 
            StackArray[++Top] = data;
        }
    }
    void Pop()
    { // this is the deletion method in a static stack
        if (IsEmpty())
        {
            cout << "The stack is empty so there are no more elements to remove, so add some in so you can delete" << endl;
            return;
        }
        else
        {
            Top--;
        }
    }
    int Size()
    {
        if (IsEmpty() == true)
        {
            cout << "The stack is empty" << endl;
            return -1;
        }
        else
            return Top + 1;
    }
    void Display()
    {
        if (IsEmpty() == true)
        {
            cout << "The stack is empty so no elements to display" << endl;
            return;
        }
        else
        {
            for (int i = Top; i >= 0; i--)
            {
                cout << StackArray[i] << endl;
            }
        }
    }
    int Top()
    {
        return StackArray[Top];
    }
};


int main () {
    Stack stk = Stack();  
       
        // stk.Push(100);  stk.Push(200); stk.Push(300); stk.Push(400); stk.Push(500); 
        // stk.Display(); 
        // cout << "\nPoping..\n";
        // stk.Pop();    
        // stk.Display(); 




system ("pause");
    return 0;
}