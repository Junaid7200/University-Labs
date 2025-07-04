#include <iostream>
using namespace std;

/* We have two types of stacks, static staacks and dynamic stackss. static stacks use arrays and dynamic stacks use linked lists.
the following is code for static stacks, according to slide No 5*/

const int stackSize = 10; // the size of the stack is hardcoded here, will use this to make the array

class Stack
{
public:
    int StackArray[stackSize];
    int Top; // just like in a linked list, we kept track of the head (jis ko hum first bhi kehte hain), in a stack we must keep track of the of the tail, which we call top
    // element insert and delete dono end se hotte hain stack mein so that's why we need to keep track of the tail/top.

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
    { // this method simply checks if the stack is full or not
        if (Top == stackSize - 1) //if we got 5 elements and indexing starts from 1 then at the end we would get 4 as the last index so thats why we did stacksize - 1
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
        { // now if the top is initalized with 0 in the default constructor then array indexing would start from 1 using the following code, and index 0 of the array would be empty.....................
            // we can work around this using multiple conditions or just set top to -1 initially since -1 +1 is 0 so we start from 0 index of array then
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
            for (int i = Top ; i >= 0; i--) {
                cout << StackArray[i] << endl;
            }
        }
    }

};

//CHAR ARRAY STACK
int const CharStackSize = 20;

class CharStack {
    public:
    char charArray[CharStackSize];
    int Top;

    CharStack () {
        Top = -1;
    }

    bool IsEmpty() {
        if (Top == -1) {
            //cout << "The stack is empty so no elements to display" << endl;
            return true;
        }
        else {
            return false;
        }

    }
    bool IsFull () {
        if (Top == CharStackSize - 1) {
            //cout << "The stack is full so no elements to display" << endl;
            return true;
    }
    else {
        return false;
    }
}
void Push(char data)
    { // this is the insertion method for a stack, it's called push
        if (IsFull() == true)
        {
            cout << "The stack is full so there is no space for new elements, sorry to disappoint mate" << endl;
            return;
        }
        else
        { // now if the top is initalized with 0 in the default constructor then array indexing would start from 1 using the following code, and index 0 of the array would be empty.....................
            // we can work around this using multiple conditions or just set top to -1 initially since -1 +1 is 0 so we start from 0 index of array then
            charArray[++Top] = data;
        }
    }
    void Pop() {
        if (IsEmpty()) {
            cout << "The stack is empty so no elements to POP" << endl;
            return;
        }
        else {
            --Top;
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
            for (int i = Top ; i >= 0; i--) {
                cout << charArray[i] << endl;
            }
        }
    }

    char Top() {
        return charArray[Top];
    }
    

};


// APPLICATION 1:

// INFIX TO POSTFIX: also known as reverse polish notation


int Precedence(char operand)
{
    // the method accepts an operand such as * / + or - and assigns a precedence to it
    // again, precedence goes like ^ then * / then + - from high to low
    if (operand == '^')
        return 3; // highest precedence
    else if (operand == '/' || operand == '*')
        return 2;
    else if (operand == '+' || operand == '-')
        return 1; // lowest precedence
    else
        return -1;
}

void InfixToPost (string infix) {
    CharStack stacker = CharStack();
    string Postfix;

    for (char op : infix) {
         if ((op >= 'a' && op <= 'z') || (op >= 'A' && op <= 'Z') || (op >= '0' && op <= '9'))
        {
            // so if we have an operand like a b c or d in the above example or even if we have values instead of a b c d like 1 2 3 4 etc, we store them directly into the postfix string
            Postfix += op;
        }

        // case 1: ( encountered
        else if (op == '(')
        { // if we got an opening parenthesis in op, then we push it into our stack
            stacker.Push(op);
        }

        // case 2: ) encountered
        else if (op == ')')
        { // now if we have a closing parenthesis, then we will basically take all the elements inside our stack out, and put
            // them all into the postfix string, lets say the postfix string is ab currently and lets say the stack has "( +" in it.
            // and it now encounters ")" inside op. it will take out + and ( from the stack and
            // put + into the postfix string, and discard ( so the post fix would look something like ab+, the + was taken out from the stack and put into postfix string
            while (stacker.Top() != '(')
            {
                Postfix += stacker.Top();
                stacker.Pop();
            }
            stacker.Pop(); // pop the ( opening parenthesis lastly
        }
        // case 4: operators encountered
        else
        {                                 // this case is when we encounter an operator
            while (!stacker.IsEmpty() && // simply put, if we have a operator in op and an operator as the top of the stack, we will compare their precedence, if op has lower or equal precedence to top then the top will be popped and put into the postfixstring
                   (Precedence(infix[i]) < Precedence(stacker.Top()) ||
                    (Precedence(infix[i]) == Precedence(stacker.Top())
                     /*&& Associativity(infix[i]) == 'L')*/)))
            { // the associativity method is commented out since sir didn't teach in class how to infix/postfix it so it's probably out of the syllabus

                Postfix += stacker.Top();
                stacker.Pop();
            }
            stacker.Push(op);
        }
    }
    }
}

int main()
{
//INT STAck    
    // cout << "The total size of the stack is 10, entering 1 2 3 4 5 and 6 for now" << endl;
    // Stack S1 = Stack();
    // S1.Push(1);
    // S1.Push(2);
    // S1.Push(3);
    // S1.Push(4);
    // S1.Push(5);
    // S1.Push(6);
    // cout << "Displaying after insertion : " << endl;
    // S1.Display();
    // cout << "Removing 3 element from the stack and displaying again" << endl;
    // S1.Pop();
    // S1.Pop();
    // S1.Pop();
    // S1.Display();
    // int s = S1.Size();
    // cout << "the size of the stack is : " << s << endl;



//CHAR STACK
    cout << "The total size of the stack is 10, entering A B C D E and F for now" << endl;
    CharStack S2 = CharStack();
    S2.Push('A');
    S2.Push('B');
    S2.Push('C');
    S2.Push('D');
    S2.Push('E');
    S2.Push('F');
    cout << "Displaying after insertion : " << endl;
    S2.Display();
    cout << "Removing 3 element from the stack and displaying again" << endl;
    S2.Pop();
    S2.Pop();
    S2.Pop();
    S2.Display();
    int s = S2.Size();
    cout << "the size of the stack is : " << s << endl;
    
    system("pause");

    return 0;
}