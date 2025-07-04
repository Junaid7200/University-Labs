#include <iostream>
#include <cmath>
using namespace std;


class int_Node {
    public:
    int data;
    int_Node* next;

    int_Node(int data) {
        this -> data = data;
        this -> next = NULL;
}
void setData(int data) { this -> data = data; }
void setNext(int_Node* node) { this -> next = node; }
int getData() { return this -> data; }
int_Node* getNext() { return this -> next; }
};

class int_LinkedList {
    public:
    int_Node* Head;
    int size;
    int currentSize = 0;
    void setSize(int s) { this -> size = s; }
    int GetCurrentSize() {return currentSize;}

    int_LinkedList() {
        Head = NULL;
    }
    int_LinkedList(int size) {
        Head = NULL;
        setSize(size);
    }
    bool isFull() {
        if (currentSize == size) {
            return true;
        }
        else {
            return false;
        }
    }
    bool isEmpty() {
        if (Head == NULL) {
            return true;
        }
        else {
            return false;
        }
    }
 // Insert a new node with the given value at the beginning of the list
    void insert(int value) {
        if (isFull()) {
            cout << "List is full" << endl;
            return;
        }
        int_Node* newNode = new int_Node(value);
        newNode->next = Head;
        Head = newNode;
        currentSize++;
    }

// Delete the first node (i.e., the head) of the list
void Delete() {
    if (isEmpty())
        return;

    int_Node* temp = Head;
    Head = Head->next;
    currentSize--;
    delete temp;
}

    void displayBackwards() {
        int_Node* temp = Head;
        while (temp != nullptr) {
            cout << temp->getData() << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    int top() {
        return Head->getData();
    }
};


class int_Stack {
    public:
int_LinkedList list;

int_Stack (int size)
    {
    list = int_LinkedList(size);
}
void push(int data) {
    list.insert(data);
}
void pop() {
    list.Delete();
}
int Top() {
    return list.top();
}
int size() {
    return list.GetCurrentSize();
}
bool isEmpty() {
    if (list.GetCurrentSize() == 0) {
        return true;
    }
    else {
        return false;
    }
}
void display() {
    list.displayBackwards();
}
};

// int evaluatePostfix(char postfix[], int size) {

// int_Stack stack = int_Stack(5);

// for (int i = 0; i < size; i++) {
//     if (isdigit(postfix[i])) {
//         stack.push(postfix[i] - '0');
//     }
//     else 
//     {
//         int op2 = stack.Top();
//         stack.pop();
//         int op1 = stack.Top();
//         stack.pop();
//         switch (postfix[i]) {
//             case '+': stack.push(op1 + op2); break;
//             case '-': stack.push(op1 - op2); break;
//             case '*': stack.push(op1 * op2); break;
//             case '/': stack.push(op1 / op2); break;
//             case '^':  int result = 1;
//                     for (int j = 0; j < op2; j++) {
//                         result *= op1;
//                     }
//                     stack.push(result);
//                     break;
//         }
//     }
// }

// return stack.Top();
// }


// int evaluatePostfix(char postfix[], int size) {
//     int_Stack stack = int_Stack(size);

//     for (int i = 0; i < size; i++) {
//         if (isdigit(postfix[i])) {
//             int operand = 0;
//             while (isdigit(postfix[i])) {
//                 operand = operand * 10 + (postfix[i] - '0');
//                 i++; // Move to the next character
//             }
//             i--; // Move back one character since we've gone one step ahead in the loop
//             stack.push(operand);
//         }
//         else {
//             int op2 = stack.Top();
//             stack.pop();
//             int op1 = stack.Top();
//             stack.pop();
//             switch (postfix[i]) {
//             case '+': stack.push(op1 + op2); break;
//             case '-': stack.push(op1 - op2); break;
//             case '*': stack.push(op1 * op2); break;
//             case '/': stack.push(op1 / op2); break;
//             case '^': {
//                 int result = 1;
//                 for (int j = 0; j < op2; j++) {
//                     result *= op1;
//                 }
//                 stack.push(result);
//                 break;
//             }
//             }
//         }
//     }
//     return stack.Top();
// }



int main () {

    char array[] = {'5', '2', '^', '3', '*'};
    cout << "Result 1: " << evaluatePostfix(array, 5) << endl;

    char array2[] = {'2', '1', '0', '^', '3', '*'};
    cout << "Result 2: " << evaluatePostfix(array2, 6) << endl;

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