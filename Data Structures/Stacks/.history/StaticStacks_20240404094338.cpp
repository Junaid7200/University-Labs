#include <iostream>
#include <string>
using namespace std;

/* We have two types of stacks, static staacks and dynamic stackss. static stacks use arrays and dynamic stacks use linked lists.
the following is code for static stacks, according to slide No 5*/

const int stackSize = 10; // the size of the stack is hardcoded here, will use this to make the array

class Stack
{
public:
    int StackArray[stackSize];
    int top; // just like in a linked list, we kept track of the head (jis ko hum first bhi kehte hain), in a stack we must keep track of the of the tail, which we call top
    // element insert and delete dono end se hotte hain stack mein so that's why we need to keep track of the tail/top.

    Stack()
    { // default constructor
        top = -1;
    }
    bool IsEmpty()
    { // this method simply checks if the stack is empty or not
        if (top == -1)
        {
            return true;
        }
        else
            return false;
    }
    bool IsFull()
    {                             // this method simply checks if the stack is full or not
        if (top == stackSize - 1) // if we got 5 elements and indexing starts from 1 then at the end we would get 4 as the last index so thats why we did stacksize - 1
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
            StackArray[++top] = data;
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
            top--;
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
            return top + 1;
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
            for (int i = top; i >= 0; i--)
            {
                cout << StackArray[i] << endl;
            }
        }
    }
    int Top()
    {
        return StackArray[top];
    }
};

// CHAR ARRAY STACK
int const CharStackSize = 20;

class CharStack
{
public:
    char charArray[CharStackSize];
    int top;

    CharStack()
    {
        top = -1;
    }

    bool IsEmpty()
    {
        if (top == -1)
        {
            // cout << "The stack is empty so no elements to display" << endl;
            return true;
        }
        else
        {
            return false;
        }
    }
    bool IsFull()
    {
        if (top == CharStackSize - 1)
        {
            // cout << "The stack is full so no elements to display" << endl;
            return true;
        }
        else
        {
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
            charArray[++top] = data;
        }
    }
    void Pop()
    {
        if (IsEmpty())
        {
            cout << "The stack is empty so no elements to POP" << endl;
            return;
        }
        else
        {
            --top;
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
            return top + 1;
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
            for (int i = top; i >= 0; i--)
            {
                cout << charArray[i] << endl;
            }
        }
    }
    char Top()
    {
        return charArray[top];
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

void InfixToPost(string infix)
{
    CharStack stacker = CharStack();
    string Postfix;

    for (char op : infix)
    {

        if ((op >= 'a' && op <= 'z') || (op >= 'A' && op <= 'Z') || (op >= '0' && op <= '9'))
        {
            Postfix += op;
        }
        else if (op == '(')
        {
            stacker.Push(op);
        }
        else if (op == ')')
        {
            while (stacker.Top() != '(')
            {
                Postfix += stacker.Top();
                stacker.Pop();
            }
            stacker.Pop();
        }
        else
        {
            while (!stacker.IsEmpty() && // simply put, if we have a operator in op and an operator as the top of the stack, we will compare their precedence, if op has lower or equal precedence to top then the top will be popped and put into the postfixstring
                   (Precedence(op) < Precedence(stacker.Top()) ||
                    (Precedence(op) == Precedence(stacker.Top()))))
            {
                Postfix += stacker.Top();
                stacker.Pop();
            }
            stacker.Push(op);
        }
    }

    while (!stacker.IsEmpty())
    {
        Postfix += stacker.Top();
        stacker.Pop();
    }
    cout << "Postfix : " << Postfix << endl;
}

// APPLICATION 2:

//======================================EVALUATION OF POSTFIX EXPRESSION======================================//below

int EvaluatePostfix(string Postfix)
{
    Stack staky = Stack();

    for (char op : Postfix)
    {
        if (isdigit(op))
        {
            staky.Push(op - '0');
        }
        else
        {
            int operand2 = staky.Top();
            staky.Pop();
            int operand1 = staky.Top();
            staky.Pop();

            switch (op)
            {
            case '+':
                staky.Push(operand2 + operand1);
                break;
            case '-':
                staky.Push(operand2 - operand1);
                break;
            case '*':
                staky.Push(operand2 * operand1);
                break;
            case '/':
                staky.Push(operand2 / operand1);
                break;
            default:
                cout << "Invalid operator encountered: " << op << endl;
                break;
            }
        }
    }
    if (staky.Size() != 1)
    {
        cout << "Invalid postfix expression." << endl;
        return -1;
    }

    return staky.Top();
}

// APPLICATION 3:

//======================================DECIMAL TO BINARY CONVERSION======================================//below

string DecimalToBinary(int decimal)
{
    Stack BinaryStack = Stack();
    string binaryString = "";

    if (decimal == 0)
    {
        return 0;
    }

    while (decimal > 0)
    {
        int remainder = decimal % 2;
        BinaryStack.Push(remainder);
        decimal /= 2;
    }

    while (!BinaryStack.IsEmpty())
    {
        binaryString += to_string(BinaryStack.Top());
        BinaryStack.Pop();
    }

    return binaryString;
}

// APPLICATION 4:

//======================================BALANCE SEQUENCE CHECKING======================================//below

bool IsSymbolsBalanced(string brack)
{
    CharStack stackize = CharStack();

    for (char op : brack)
    {
        if (stackize.IsEmpty())
        {
            stackize.Push(op);
        }
        else if ((stackize.Top() == '(' && op == ')') || (stackize.Top() == '{' && op == '}') || (stackize.Top() == '[' && op == ']'))
        {
            stackize.Pop();
        }
        else
        {
            stackize.Push(op);
        }
    }

    if (stackize.IsEmpty())
    {
        return true;
    }
    else
    {
        return false;
    }
}
int main()
{

    // cout << "Application 1 : infix to postfix" << endl;
    // string infix = "(1+2)*(3+4)+5";
    // cout << "Infix : " << infix << endl;
    // InfixToPost(infix);

    // cout << "Application 2 : Evaluate the postfix" << endl;
    // cout << "The result of the Postfix 12+34+*5 is : " << EvaluatePostfix("12+34+*5+") << endl;

    // cout << "Application 3 : Decimal to Binary conversion" << endl;
    // int dec = 85;
    // cout << "Decimal number : " << dec << endl;
    // cout << "Binary number : " << DecimalToBinary(dec) << endl;

    // cout << "Application 4 : Checking the Balance Sequence" << endl;
    // string bracketsss = "[()]{}{[()()]()}";
    // cout << "The entered stirng of brackets is : " << bracketsss  << endl;
    // if (IsSymbolsBalanced(bracketsss))
    //     cout << "The entered string of brackets is balanced" << endl;
    // else
    //     cout << "The entered string of brackets is Not Balanced" << endl;

    // while (true)
    // {
    //     int choice = 0;
    //     cout << "Press the corresponding number for the  application you want to run:\n1. convert infix to postfix\n2. evaluate a postfix\n3. Convert a decimal number to a binary number\n4. Check if the symbols are balanced\n5. Exit\n";
    //     cin >> choice;
    //     if (choice == 1)
    //     {
    //         string infix = "";
    //         cout << "Enter an infix expression without any spaces" << endl;
    //         cin >> infix;
    //         InfixToPost(infix);
    //     }
    //     else if (choice == 2)
    //     {
    //         string postfix = "";
    //         cout << "Enter a postfix expression " << endl;
    //         cin >> postfix;
    //         cout << "The result of the entered Postfix is : " << EvaluatePostfix(postfix) << endl;
    //     }
    //     else if (choice == 3)
    //     {
    //         int decimalVal;
    //         cout << "enter a decimal number to convert to binary" << endl;
    //         cin >> decimalVal;
    //         cout << "Binary number : " << DecimalToBinary(decimalVal) << endl;
    //     }
    //     else if (choice == 4)
    //     {
    //         string brack;
    //         cout << "Enter a string of brackets to check if it is balanced or not" << endl;
    //         cin >> brack;
    //         if (IsSymbolsBalanced(brack))
    //             cout << "The entered string of brackets is balanced" << endl;
    //         else
    //             cout << "The entered string of brackets is Not Balanced" << endl;
    //     }
    //     else
    //     {
    //         cout << "Goodbye" << endl;
    //         break;
    //     }
    // }

    system("pause");

    return 0;
}