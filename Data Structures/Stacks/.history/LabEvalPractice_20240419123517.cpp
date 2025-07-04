#include <iostream>
#include <cmath>
#include <string>
#include <algorithm>
using namespace std;

class int_Node
{
public:
    int data;
    int_Node *next;

    int_Node(int data)
    {
        this->data = data;
        this->next = NULL;
    }
    void setData(int data) { this->data = data; }
    void setNext(int_Node *node) { this->next = node; }
    int getData() { return this->data; }
    int_Node *getNext() { return this->next; }
};

class int_LinkedList
{
public:
    int_Node *Head;
    int size;
    int currentSize = 0;
    void setSize(int s) { this->size = s; }
    int GetCurrentSize() { return currentSize; }

    int_LinkedList()
    {
        Head = NULL;
    }
    int_LinkedList(int size)
    {
        Head = NULL;
        setSize(size);
    }
    bool isFull()
    {
        if (currentSize == size)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    bool isEmpty()
    {
        if (Head == NULL)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    // Insert a new node with the given value at the beginning of the list
    void insert(int value)
    {
        if (isFull())
        {
            cout << "List is full" << endl;
            return;
        }
        int_Node *newNode = new int_Node(value);
        newNode->next = Head;
        Head = newNode;
        currentSize++;
    }

    // Delete the first node (i.e., the head) of the list
    void Delete()
    {
        if (isEmpty())
            return;

        int_Node *temp = Head;
        Head = Head->next;
        currentSize--;
        delete temp;
    }

    void displayBackwards()
    {
        int_Node *temp = Head;
        while (temp != nullptr)
        {
            cout << temp->getData() << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    int top()
    {
        return Head->getData();
    }
};

class int_Stack
{
public:
    int_LinkedList list;

    int_Stack(int size)
    {
        list = int_LinkedList(size);
    }
    void push(int data)
    {
        list.insert(data);
    }
    void pop()
    {
        list.Delete();
    }
    int Top()
    {
        return list.top();
    }
    int size()
    {
        return list.GetCurrentSize();
    }
    bool isEmpty()
    {
        if (list.GetCurrentSize() == 0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    void display()
    {
        list.displayBackwards();
    }
};

int evaluatePostfix(string exp)
{
    int_Stack stack = int_Stack(exp.length());
    int dig = 0;
    int i = 0;
    while (i < exp.length())
    {
        char e = exp[i];
        if (isdigit(exp[i]))
        {
            dig = dig * 10 + (exp[i] - '0');
        }
        else if (exp[i] == ' ')
        {
            stack.push(dig);
            dig = 0;
        }
        else
        {
            int op2 = stack.Top();
            stack.pop();
            int op1 = stack.Top();
            stack.pop();
            switch (e)
            {
            case '+':
                stack.push(op1 + op2);
                break;
            case '-':
                stack.push(op1 - op2);
                break;
            case '*':
                stack.push(op1 * op2);
                break;
            case '/':
                stack.push(op1 / op2);
                break;
            case '^':
                int result = 1;
                for (int j = 0; j < op2; j++)
                {
                    result *= op1;
                }
                stack.push(result);
                break;
            }
            i++; // ignoring the space after an operator
        }
        i++; // while loop counter variable
    }

    return stack.Top();
}

// CHAR STACK
class char_Node
{
public:
    char data;
    char_Node *next;
    char_Node() {}
    char_Node(char data)
    {
        this->data = data;
    }
    void setData(char_Node) { this->data = data; }
    char getData() { return data; }
    void setNext(char_Node *next) { this->next = next; }
    char_Node *getNext() { return next; }
};

class char_LinkedList
{
public:
    char_Node *Head;
    int size;
    int currentSize = 0;
    int getCurrentSize() { return currentSize; }
    char_LinkedList()
    {
        Head = NULL;
    }
    char_LinkedList(int s)
    {
        Head = NULL;
        size = s;
    }
    bool isEmpty()
    {
        if (Head == NULL)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    bool isFull()
    {
        if (currentSize == size)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    char Top()
    {
        if (isEmpty())
        {
            cout << "Stack is empty" << endl;
            return -1;
        }
        else
        {
            return Head->data;
        }
    }
    void insert(char data)
    {
        if (isFull())
        {
            cout << "The stack is full" << endl;
            return;
        }
        else
        {
            char_Node *newNode = new char_Node(data);
            newNode->next = Head;
            Head = newNode;
            currentSize++;
        }
    }
    void Delete()
    {
        if (isEmpty())
        {
            cout << "The stack is empty" << endl;
            return;
        }
        else
        {
            char_Node *temp = Head;
            Head = Head->next;
            delete temp;
            currentSize--;
        }
    }
    void displayBackwards()
    {
        char_Node *temp = Head;
        while (temp != NULL)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

class char_Stack
{
public:
    char_LinkedList list;
    char_Stack()
    {
        list = char_LinkedList();
    }
    char_Stack(int size)
    {
        list = char_LinkedList(size);
    }
    void push(char data)
    {
        list.insert(data);
    }
    void pop()
    {
        return list.Delete();
    }
    char Top()
    {
        return list.Top();
    }
    int size()
    {
        return list.currentSize;
    }
    void display()
    {
        list.displayBackwards();
    }
    bool isEmpty()
    {
        return list.isEmpty();
    }
};

int checkPrecedence(char operand)
{
    if (operand == '+' || operand == '-')
    {
        return 1;
    }
    else if (operand == '*' || operand == '/')
    {
        return 2;
    }
    else if (operand == '^')
    {
        return 3;
    }
    else
    {
        return -1;
    }
}
string infixToPostfix(string infix)
{
    char_Stack stacker = char_Stack(infix.length());
    string postfix = "";

    for (char op : infix)
    {
        if (op == ' ')
        {
            continue;
        }
        else if ((op >= 'a' && op <= 'z') || (op >= 'A' && op <= 'Z') || (op >= '0' && op <= '9'))
        {
            postfix += op;
        }
        else if (op == '(')
        {
            stacker.push(op);
        }
        else if (op == ')')
        {
            while (stacker.Top() != '(')
            {
                postfix += stacker.Top();
                stacker.pop();
            }
            stacker.pop();
        }
        else if (checkPrecedence(op) > checkPrecedence(stacker.Top()))
        {
            stacker.push(op);
        }
        else
        {
            while (checkPrecedence(op) <= checkPrecedence(stacker.Top()))
            {
                postfix += stacker.Top();
                stacker.pop();
            }
            stacker.push(op);
        }
    }
    while (!stacker.isEmpty())
    {
        postfix += stacker.Top();
        stacker.pop();
    }
    
    //cout << "INFIX: " << infix << endl;
    //cout << "POSTFIX: " << postfix << endl;
    return postfix;
}


string decimalTOBinary (int decimal) {
    int_Stack stack = int_Stack(20);
    string binary = "";
    int Resize = 0;
    if ( decimal == 0) {
        return "";
    }
    while (decimal > 0) {
        int remainder = decimal % 2;
        stack.push(remainder);
        decimal /= 2;
        Resize++;
    }
    stack.list.size = Resize;
    while (!stack.isEmpty()) {
        binary += to_string(stack.Top());
        stack.pop();
    }
    cout << "Binary: " << binary << endl;
    return binary;

}

void CheckBalance(string brackets) {
    char_Stack stacker = char_Stack(brackets.length());
    for (char x: brackets) {
        if (stacker.isEmpty()) {
            stacker.push(x);
        }
        else if ((x == '}' && stacker.Top() == '{') 
            || (x == ')' && stacker.Top() == '(')
            || (x == ']' && stacker.Top() == '['))  
            {
                stacker.pop();
        }
        else {
            stacker.push(x);
        }
    }

    if (stacker.isEmpty()) 
    {
        cout << "The given string is balanced";
    }
    else 
    {
        cout << "The given string is not balanced";
    }
}

string InfixToPrefix(string infix)
{

    // Step 1: Reverse the input infix expression
    reverse(infix.begin(), infix.end()); // write #include <algorithm>     ; you need that header file in order to use the reverse method

   // Step 2: Swap opening and closing parentheses
    for (int i = 0; i < infix.length(); i++) {
        if (infix[i] == '(') {
            infix[i] = ')';
        } 
        else if (infix[i] == ')') {
            infix[i] = '(';
        }
    }
    // Step 3: Convert the modified infix expression to postfix
    string postfix = infixToPostfix(infix);

    // Step 4: Reverse the postfix expression to get the prefix expression
    reverse(postfix.begin(), postfix.end());

    cout << "The Prefix is " << postfix << endl;
    return postfix;
}


int main()
{

string infix = "(a+b)*(c+d)+e";

cout << InfixToPrefix(infix) << endl;
    // string c = "{[]";
    // CheckBalance(c);
//     string exp="1 2 + 3 4 + * 5 +";
//     cout << "Result: " << evaluatePostfix(exp) << endl;

    // string infix = "(1+2)*(3+4)+5";
    // infixToPostfix(infix);

    // int decimal = 85;
    // decimalTOBinary(decimal);



    /*char_Stack stacker = char_Stack(5);
    stacker.push('a');
    stacker.push('+');
    stacker.push('b');
    stacker.push('*');
    stacker.push('c');
    stacker.display();
    cout << stacker.size() << endl;
    cout << stacker.Top() << endl;
    stacker.pop();
    stacker.pop();
    stacker.pop();
    stacker.display();
    cout << stacker.size() << endl;
    cout << stacker.Top() << endl;*/

    /*int_Stack stack = int_Stack(5);
    stack.push(10);
    stack.push(20);
    stack.push(30);
    stack.push(40);
    stack.push(50);
    cout << stack.Top() << endl;
    cout << stack.size() << endl;
    stack.display();
    stack.pop();
    stack.pop();
    stack.pop();
    cout << stack.Top() << endl;
    cout << stack.size() << endl;
    stack.display();*/

    // int_LinkedList l1 = int_LinkedList(5);
    // l1.insert(10);
    // l1.insert(20);
    // l1.insert(30);
    // l1.insert(40);
    // l1.insert(50);
    // l1.displayBackwards();
    // cout << l1.GetCurrentSize() << endl;
    // l1.Delete();
    // l1.Delete();
    // l1.displayBackwards();
    // cout << l1.GetCurrentSize() << endl;
    // //l1.insert(30);
    // l1.insert(40);
    // l1.displayBackwards();
    // cout << l1.GetCurrentSize() << endl;
    // //l1.displayBackwards();

    return 0;
}