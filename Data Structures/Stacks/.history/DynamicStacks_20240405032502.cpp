#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
// dynamic stacks are created using linked lists, you can use singly or doubly or circular linked lists i guess...the following code is for dynamic stacks using doubly linked lists
// the goal is to insert at the end of the stack, delete from the end of the stack and also display the linked list in reverse order just like how stacks should be
// displayed.

// node class for the linked list
class Node
{
public:
    char Data;
    Node *next;
    Node *previous;

public:
    char getData()
    {
        return Data;
    }
    Node *getNext()
    {
        return next;
    }
    Node *getPrev()
    {
        return previous;
    }
    void setPrev(Node *n)
    {
        previous = n;
    }
    void setData(char data)
    {
        this->Data = data;
    }
    void setNext(Node *n)
    {
        this->next = n;
    }

    Node() {}

    Node(char Data)
    {
        this->Data = Data;
    }
    Node(char Data, Node *Next)
    {
        this->Data = Data;
        next = Next;
    }
};

// the doubly linked list class to create doubly linked lists in our stack
class DoublyList
{

public:
    Node *Head; // this is the head of the list
    DoublyList()
    {
        Head = NULL;
    }
    // need to print the list backwards since stack ke ander ulta display hota hai sab. so 1->2->3 should be 3 2 1. but addresses same his rehege next and prev ke
    void printBackwards()
    {
        if (!Head)
        {
            cout << "stack is empty." << endl;
            return;
        }

        Node *tail = Head;
        while (tail->getNext() != NULL)
        {
            tail = tail->getNext();
        }

        Node *current = tail;
        while (current != NULL)
        {
            cout << current->getData() << endl;
            current = current->getPrev();
        }
        cout << endl;
    }

    // insert method for list, but remember, only insert at the end since it's a stack
    void InsertNode(char data)
    {
        Node *newNode = new Node(data);
        newNode->setNext(NULL);
        newNode->setPrev(NULL);
        // if this is the first insertion
        if (!Head)
        {
            Head = newNode;
            return;
        }

        Node *current = Head;

        while (current->getNext() != NULL)
        {

            current = current->getNext();
        }
        // now the last element is stored in current
        current->setNext(newNode);
        newNode->setPrev(current);
    }

    // deletion method for linked list but we can only delete the last element since its a stack
    void DeleteLastNode()
    {
        if (!Head)
        {
            cout << "the stack is empty" << endl;
            return;
        }
        // if the header is the element to be deleted
        if (Head->getNext() == NULL) // if head is the only element in the list
        {
            Node *temp = Head;
            delete temp;
            Head = NULL;
            return;
        }
        // delete the last element in the list simply
        Node *current = Head;
        while (current->getNext() != NULL)
        {
            current = current->getNext();
        }
        // now current is the last element of the list
        Node *temp = current;              // for instance, current is 5
        current->getPrev()->setNext(NULL); // 4 is pointing towards null now since it will be the last element since we will delete 5
        delete temp;
        return;
    }
    // this method returns the top element of the list
    char FindTop()
    {
        Node *current = Head;
        char top;
        while (current->getNext() != NULL)
        {
            current = current->getNext();
        }

        top = current->getData();
        return top;
    }
};

// This is the stack class where we will implement the above linked list
class Stack
{
public:
    // data member would be a object of the linked list class
    DoublyList List;

    // default constructor
    Stack()
    {
        List = DoublyList();
    }

    // displaying the stack
    void Display()
    {
        List.printBackwards();
    }
    // inserting values into the stack, inserting at the end or at the top to be exact
    void Push(char data)
    {
        List.InsertNode(data);
        // cout << data << " has been inserted into the stack " << endl;
    }
    // deleting the top element of the stack, jo element sab se baad mein insert hua hai basically
    void Pop()
    {
        List.DeleteLastNode();
        // cout << "The top element has been removed from the stack." << endl;
    }
    // return the top most element of the stack
    char Top()
    {
        // cout << "the top most element of the stack is : " << List.FindTop() << endl;
        return List.FindTop();
    }
    // check if the stack is empty or not
    bool IsEmpty()
    {
        if (List.Head == NULL)
        {
            return true;
        }
        else
            return false;
    }
};

// APPLICATION 1:

// INFIX TO POSTFIX: also known as reverse polish notation
// the use case and logic:
// The compiler scans the expression either from left to right or from right to left. Consider the expression: a + b * c + d
// The compiler first scans the expression to evaluate the expression b * c, then again scans the expression to add a to it.
// The result is then added to d after another scan.
// The repeated scanning makes it very inefficient. Infix expressions are easily readable and solvable by humans whereas the computer cannot differentiate the operators and parenthesis easily so, it is better to convert the expression to postfix(or prefix) form before evaluation.
// The corresponding expression in postfix form is abc*+d+. The postfix expressions can be evaluated easily using a stack.

// simply, ager expression infix hai to phir compiler ko multiples times scan kerna pere ga kyuu ke precedence ka order nai pta, ager experssion pehle hi
// postfix form mein hai to phir compiler ko multiples times scan nai kerna perega since precedence perfect order mein hai already. matlb ager expression
// already high to low precedence mein hai to phir its easier for the compiler

// OPERATOE PRECEDENCE:
// sab se pehle parenthesis wala expression
// uske baad power if there is any power (eg: 2^2)
// uske baas multiply and divide
// uske baad plus and minus
// so ager uper wala expressioon consider kerein: a + b * c + d........pehle b and c multiply honge, phir a ko b*c ke result mein addd kereinge, and us ke baad
// a + b * c ka jo result tha, us mein d ko add kerenge. multiply pehle kiya since * ki precendence ziyada hai

// Now, for the infix to postfix method, pehle to aik method chahiye hoga just to see what is the precedence of the operators in our infix expression
// matlb, it should accept an operand such as * or + or - etc and tell ke iss operand ki kya precedence hai.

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

// EXTRAAAAA:
// so normally we have 4 operators in our infixes, * / + - and all 4 of them go from left to right if the precedence is the same
// like, if we have a + b - c, to phir we know that expression ko simply left to right solve kerna hai even though sab operators ki precedence same hai
// something like this ((a+b) - c)
// but what if we throw ^ as in power into the midst? power would be evaluated from right to left. like, say we have 2^3^4, that would be (2^(3^4)) basically
// so we need something that could tell us if the operator is a power (^) operator or the other normal 4 operator,  because ager power operator hai to phir
// it should be right to left not left to right, thati s what the method below does

// char Associativity(char c)
// { // the methods takes in an operand just like the precedence method
//     if (c == '^')
//         return 'R'; // if the operator is a power operator then it return R which represents right-associative simply
//     return 'L';     // Default to left-associative cz baki sab operator * / + and - left to right solve hotte hain
// }

// now we are ready to make the main method. main method mein humme 2 cheezay chahiye, aik string to store the resulting postfix, lets call it postfix string
// and aik stack to store the operators and the parenthesis in it and then use them according to precedence

// here is how it should all work
// lets say we have an infix (a + b + c + d), here is how this method would work using a loop to iterate through the entire infix stirng one char at a time
// iteration 1: stack = (    ; postfix string = empty        //opening parenthesis ko stack mein store kerwa diya
// iteration 2: stack = ( ; postfix string = a               // a operand ko string mein store kerwa diya
// iteration 3: stack = ( + ; postfix string = a             // + operator ko stack mein store kerwa diya
// iteration 4: stack = ( + ; postfix string = ab            // b operand ko string mein store kerwa diya
// iteration 5: stack = ( + ; postfix string = ab+           //same precedence encountered since + pehle hi stack mein hai, so pop the top (which is +) and put into postfix string and put the new plus in the stack
// iteration 6: stack = ( + ; postfix string = ab+c          // c operand ko string mein store kerwa diya
// iteration 7: stack = ( +; postfix string = ab+c+          //same precedence encountered again so pop and put into postfix string and store new + in stack
// iteration 8: stack = ( +; postfix string = ab+c+d         // d operand ko  string mein store kerwa diya
// iteration 9: stack = empty ; postfix string = ab+c+d+     //encountered a closing parenthesis ) so pop everything in stack and put it ino postfix stirng, discard both closing and opening parenthesis

// so total 4 cases hain,
// if we encounter (         //case 1
// or if we encounter )      //case 2
// or if we encounter operands like a b c d or 1 2 3 4 etc       //case 3
// or if we encounter operators like + - / * where it would get complicated bcz of the precedences       //case 4

string InfixToPostfix(string infix)
{                             // the argument will be the infix expression, lets say it is (a + b) ^ c - d
    Stack StackOne = Stack(); // a stack object from the above stack class which has a linked list which has nodes of CHAR type since we are dealing with strings here
    string PostfixString;     // a string to store the resulting post fix

    for (int i = 0; i < infix.length(); i++)
    {                       // a for loop to run through the entire stirng of infix one by one
        char op = infix[i]; // this is one singular element of the string, so in first iteration of for loop, it is ( which is a parenthesis

        // case 3: operands encountered
        if ((op >= 'a' && op <= 'z') || (op >= 'A' && op <= 'Z') || (op >= '0' && op <= '9'))
        {
            // so if we have an operand like a b c or d in the above example or even if we have values instead of a b c d like 1 2 3 4 etc, we store them directly into the postfix string
            PostfixString += op;
        }
        // case 1: ( encountered
        else if (op == '(')
        { // if we got an opening parenthesis in op, then we push it into our stack
            StackOne.Push(op);
        }

        // case 2: ) encountered
        else if (op == ')')
        { // now if we have a closing parenthesis, then we will basically take all the elements inside our stack out, and put
            // them all into the postfix string, lets say the postfix string is ab currently and lets say the stack has "( +" in it.
            // and it now encounters ")" inside op. it will take out + and ( from the stack and
            // put + into the postfix string, and discard ( so the post fix would look something like ab+, the + was taken out from the stack and put into postfix string
            while (StackOne.Top() != '(')
            {
                PostfixString += StackOne.Top();
                StackOne.Pop();
            }
            StackOne.Pop(); // pop the ( opening parenthesis lastly
        }
        // case 4: operators encountered
        else
        {                                 // this case is when we encounter an operator
            while (!StackOne.IsEmpty() && // simply put, if we have a operator in op and an operator as the top of the stack, we will compare their precedence, if op has lower or equal precedence to top then the top will be popped and put into the postfixstring
                   (Precedence(infix[i]) < Precedence(StackOne.Top()) ||
                    (Precedence(infix[i]) == Precedence(StackOne.Top())
                     /*&& Associativity(infix[i]) == 'L')*/)))
            { // the associativity method is commented out since sir didn't teach in class how to infix/postfix it so it's probably out of the syllabus

                PostfixString += StackOne.Top();
                StackOne.Pop();
            }
            StackOne.Push(op);
        }
    }

    while (!StackOne.IsEmpty())
    {
        PostfixString += StackOne.Top();
        StackOne.Pop();
    }
    cout << "Postfix : " << PostfixString << endl;
    return PostfixString;
}

// APPLICATION 2:

//======================================EVALUATION OF POSTFIX EXPRESSION======================================//below

// evaluation is much simpler, simply ager 2 operands agaye hain string mein, so a and b let's say, and then 2 operands ke baad operator encounter hua hai
// then apply that operator to the operands, matlb a + b, and then a and b dono ko stack se pop kerdena hai and us ke result ko stack mein push kerdena hai.
// the issue is ke ab int wala stack chahiye meaning int wali linked list chahiye meaning node mein data int hai not char so gotta do that again

// MAKING NODE AND LIST AND STACK AGAIN FOR INT DATA TYPE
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

// EVALUATION METHOD
int evaluatePostfix(string postfix)
{                       // accepts a string that is already a postfix, not an infix
    INTStack Stack_INT; // make a stack, int type wala

    for (char op : postfix)
    {                    // a for loop to run through the entire string one by one, this is an enhanced for loop, kinda like foreach in c#,
                         // could do it with a normal for loop as well using postfix.length() like in the infix to postfix method
        if (isdigit(op)) // isdigit is a built in method to check if a char is from 1 to 9 or not, it returns true if char is a digit
        {
            Stack_INT.Push(op - '0'); // char ASCII code mein hota hain and in ASCII code, 10 consecutive numbers 0-9 ko represent kerte hain, which are:
            // '0' = 48 ; '1' = 49 ; '2' = 50 ; '3' = 51 and so on to '9' = 57
            // so ager char ko int mein convert kerna hai to simply char - '0' would work, lets say char = '5' ; int val = '5' - '0' which is 53 - 48 which is 5
            // same with others like if we got 3 then 51 - 48 is 3 and so on. we could probably do type casting here as well
            // anyways, ager digit aya to phir just push it into the stack
        }
        else
        {                                   // else mein obviously digit nai ayega so op would be an operator, lets say first 2 iterations mein 3 and 4 aya and wo stack mein store hogaya
            int operand2 = Stack_INT.Top(); // 4 top per hoga, so we save it in a new variable
            Stack_INT.Pop();                // we pop 4 from the stack
            int operand1 = Stack_INT.Top(); // ab yahan 3 top per hoga since 4 ko pop kerdiya pehle, so store 3 in a new variable as well
            Stack_INT.Pop();                // and ab yahan per 3 ko bhi pop kerdiya

            // ab bas simply if conditions apply kerke check kiya ke op ager operator hai to knosa wala operator hai (+ - * /),
            //  and wohi wala operation dono operands per laga diya and result ko stack mein push kerdiya
            if (op == '+')
            {
                Stack_INT.Push(operand1 + operand2);
            }
            else if (op == '-')
            {
                Stack_INT.Push(operand1 - operand2);
            }
            else if (op == '*')
            {
                Stack_INT.Push(operand1 * operand2);
            }
            else if (op == '/')
            {
                Stack_INT.Push(operand1 / operand2);
            }
            else
            {
                cout << "Invalid operator encountered: " << op << endl;
                return -1;
            }
        }
    }

    // final end per sirf stack mein aik hi element bache ga which would be the result
    return Stack_INT.Top();
}

// APPLICATION 3:

//======================================DECIMAL TO BINARY CONVERSION======================================//below

// bas decimal value ko 2 se divide kerna hai, jo remainder ayega wo stack mein store kerdenge, and that's it

// using the int stack from application 2
string DecimalToBinary(int decimal)
{                             // an argument of any decimal value
    INTStack binaryStack;     // a new int stack here
    string binaryString = ""; // a string to store the binary expression

    // Handle the case when decimal is 0
    if (decimal == 0)
    {
        return "0";
    }

    // if decimal is not zero then just divide it by 2 and push the ramainder into the stack
    while (decimal > 0)
    {
        int remainder = decimal % 2;
        binaryStack.Push(remainder);
        decimal /= 2;
    }

    // once the division is complete, append the top value of th stack to the binary string and then pop it and keep going until the stack is empty
    while (!binaryStack.IsEmpty())
    {
        binaryString += to_string(binaryStack.Top());
        binaryStack.Pop();
    }

    return binaryString;
}

// APPLICATION 4:

//======================================BALANCE SEQUENCE CHECKING======================================//below

// Input: exp = “[()]{}{[()()]()}”
// Output: Balanced
// Explanation: all the brackets are well-formed
// Input: exp = “[(])”
// Output: Not Balanced
// Explanation: 1 and 4 brackets are not balanced because
// there is a closing ‘]’ before the closing ‘(‘

// simply bas jitni bhi opening brackets hain ( { [ un sab ko stack mein push kerdena hain whenever we encounter them
// then jese hi we encounter a closing bracket, to usko stack ke top se compare kerna hai, ager same type ki hain dono brackets then
// its good and top ko pop kerna hai and move on, ager same type ki nai hain to nai balanced phir
// if pura ka pura stack empty hojaye by repeating this process then the given string of brackets would be balanced

// logic: lets say the string is :  “[()]{}{[()()]()}”
// iteration 1: [    //opening bracket so insert into the stack
// iteration 2: (    //opening bracket so insert into the stack
// iteration 3: )    //closing bracket so compare to top of stack (which is '(' ) so they are of same type so pop the top and move on, new top is : [ btw
// iteration 4: ]    //closing bracket so compare to top of stack (which is '[' ) so they are of same type so pop the top and move on, new top is : empty
// iteration 5: {    //opening bracket so insert into the stack
// iteration 6: }    //closing bracket so compare to top of stack (which is '{' ) so they are of same type so pop the top and move on, new top is : empty
// iteration 7: {    //opening bracket so insert into the stack, top is : {
// iteration 8: [    //opening bracket so insert into the stack, top is : [
// iteration 9: (    //opening bracket so insert into the stack, top is : (
// iteration 10: )   //closing bracket so compare to top of stack (which is '(' ) so they are of same type so pop the top and move on, new top is : [ btw
// iteration 11: (   //opening bracket so insert into the stack, top is : (
// iteration 12: )   //closing bracket so compare to top of stack (which is '(' ) so they are of same type so pop the top and move on, new top is : [ btw
// iteration 13: ]   //closing bracket so compare to top of stack (which is '[' ) so they are of same type so pop the top and move on, new top is : { btw
// iteration 14: (   //opening bracket so insert into the stack, top is : (
// iteration 15: )   //closing bracket so compare to top of stack (which is '(' ) so they are of same type so pop the top and move on, new top is : { btw
// iteration 16: }   //closing bracket so compare to top of stack (which is '{' ) so they are of same type so pop the top and move on, new top is : empty
// so the stack is empty at the end so we can say that the given string is balanced

// using the same char stack that i used for application 1
bool IsSymbolsBalanced(string stringofBrackets) // argument would be a string full of brackets
{
    Stack char_Stack = Stack(); // an object of the char stack class

    for (char op : stringofBrackets) // enhanced for loop like before
    {
        if (char_Stack.IsEmpty()) // check is the stack is empty, if it is then just insert the first element of the string into the stack
        {
            char_Stack.Push(op);
        }
        else if ((char_Stack.Top() == '(' && op == ')') // if any closing bracket is encountered in op then compare it to the top of the stack and see if it is of the same type
                 || (char_Stack.Top() == '{' && op == '}') || (char_Stack.Top() == '[' && op == ']'))
        {
            char_Stack.Pop(); // if it is of the same type then they match and we are goood so just pop the stack to get rid of the opening bracket since we already checked it
        }
        else
        {
            char_Stack.Push(op); // ager closing bracket nai hogi then obviously openning bracket hogi so just insert that into the stack
        }
    }

    if (char_Stack.IsEmpty()) // ager sari string check kerne ke baad stack empty hogaya hai to phir it would be balanced and if not then it won't be balanced
    {
        return true;
    }
    else
    {
        return false;
    }
}

// APPLICATION 5: INFIX TO PREFIX:

// we got 4 simple steps
// step 1: reverse the entire original infix string ; infix = (a-b/c)*(a/k-l) would be rev = )l-k/a(*)c/b-a(
// step 2: swap all the brackets now, so opening brackets become closed and closed become open ; swapped = (l-k/a)*(c/b-a)
// step 3: convert swapped into a postfix using your old infixTopostfix method (the precedence and everything remains exactly the same) ; postfix = lka/-cb/a-*
// step 4: finally, reverse the postfix again and you have your prefix ; prefix = *-a/bc-/akl, that's the answer

string InfixToPrefix(string infix)
{

    // Step 1: Reverse the input infix expression
    reverse(infix.begin(), infix.end()); // write #include <algorithm>     ; you need that header file in order to use the reverse method

    // Step 2: Swap opening and closing parentheses
    for (char &c : infix)
    {
    //     // change all the opening parentheses to closing parentheses vice versa
    //     if (c == '(')
    //     {
    //         c = ')';
    //     }
    //     else if (c == ')')
    //     {
    //         c = '(';
    //     }
    // }

    // Step 2: Swap opening and closing parentheses
    for (size_t i = 0; i < infix.length(); i++) {
        if (infix[i] == '(') {
            infix[i] = ')';
        } else if (infix[i] == ')') {
            infix[i] = '(';
        }
    }


    // Step 3: Convert the modified infix expression to postfix
    string postfix = InfixToPostfix(infix);

    // Step 4: Reverse the postfix expression to get the prefix expression
    reverse(postfix.begin(), postfix.end());

    cout << "The Prefix is " << postfix << endl;
    return postfix;
}

// APPLICATION 6: EVALUATE THE PREFIX EXPRESSION

// start from the end of the prefix string
// if operand: push to stack
// if operantor: pop 2 elements from the stack and use that operator on them

int evaluateToPrefix(string prefix)
{
    INTStack stack = INTStack();


    // use a normal for loop, not the enhanced one since we gotta start from the end
    for (int i = prefix.length(); i >= 0; i--)
    {
        if (prefix[i] >= '0' && prefix[i] <= '9')
        {
            stack.Push(prefix[i] - '0');
        }
        else
        {
            int op1 = stack.Top();
            stack.Pop();
            int op2 = stack.Top();
            stack.Pop();

            switch (prefix[i])
            {
            case '+':
                stack.Push(op2 + op1);
                break;
            case '-':
                stack.Push(op2 - op1);
                break;
            case '*':
                stack.Push(op2 * op1);
                break;
            case '/':
                stack.Push(op2 / op1);
                break;
            }
        }
    }
    cout << "the result of the stack is : " << stack.Top() << endl;
    return stack.Top();
}

int main()
{
    string infix = "(a-b/c)*(a/k-l)";
    InfixToPrefix(infix);
    string prefix = "-+7*45+20";
    evaluateToPrefix(prefix);

    // Stack stk;
    // stk.Push(100);  stk.Push(200); stk.Push(300); stk.Push(400); stk.Push(500);
    // stk.Display();
    // cout << "\nPoping..\n";     stk.Pop();     stk.Display();     system("pause");

    // cout << "Application 1 : infix to postfix" << endl;
    // string infix = "(1+2)*(3+4)+5";
    // cout << "Infix : " << infix << endl;
    // InfixToPostfix(infix);

    // cout << "Application 2 : Evaluate the postfix" << endl;
    // cout << "The result of the Postfix 12+34+*5 is : " << evaluatePostfix("12+34+*5+") << endl;

    // cout << "Application 3 : Decimal to Binary conversion" << endl;
    // int dec = 85;
    // cout << "Decimal number : " << dec  << endl;
    // cout << "Binary number : " <<  DecimalToBinary(dec) << endl;

    // cout << "Application 4 : Checking the Balance Sequence" << endl;
    // string bracketsss = "[()]{}{[()()]()}";
    // cout << "The entered stirng of brackets is : " << bracketsss  << endl;
    // if (IsSymbolsBalanced(bracketsss))
    //     cout << "The entered string of brackets is balanced";
    // else
    //     cout << "The entered string of brackets is Not Balanced";

    // while (true) {
    //     int choice = 0;
    //     cout << "Press the corresponding number for the  application you want to run:\n1. convert infix to postfix\n2. evaluate a postfix\n3. Convert a decimal number to a binary number\n4. Check if the symbols are balanced\n5. Exit\n";
    //     cin >> choice;
    //     if ( choice == 1) {
    //         string infix = "";
    //         cout << "Enter an infix expression without any spaces" << endl;
    //         cin >> infix;
    //     InfixToPostfix(infix);
    //     }
    //     else if (choice == 2) {
    //         string postfix = "";
    //         cout << "Enter a postfix expression " << endl;
    //         cin >> postfix;
    //     cout << "The result of the entered Postfix is : " << evaluatePostfix(postfix) << endl;
    //     }
    //     else if (choice == 3){
    //         int decimalVal;
    //         cout << "enter a decimal number to convert to binary" << endl;
    //         cin >> decimalVal;
    //     cout << "Binary number : " <<  DecimalToBinary(decimalVal) << endl;
    //     }
    //     else if (choice == 4) {
    //         string brack;
    //         cout << "Enter a string of brackets to check if it is balanced or not" << endl;
    //         cin >> brack;
    //         if (IsSymbolsBalanced(brack))
    //         cout << "The entered string of brackets is balanced" << endl;
    //     else
    //         cout << "The entered string of brackets is Not Balanced" << endl;

    //     }
    //     else {
    //         break;
    //         cout << "Goodbye" << endl;
    //     }
    // }

    system("pause");

    return 0;
}