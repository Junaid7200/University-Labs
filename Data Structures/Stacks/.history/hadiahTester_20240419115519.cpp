using namespace std;
#include <iostream>
#include <stack>
#include <string>

//class CNode {
//private:
//    char data;
//    CNode* next;
//public:
//    CNode() {
//        next = nullptr;
//    }
//    CNode(char v) {
//        data = v;
//        next = nullptr;
//    }
//    char GetData() {
//        return data;
//    }
//    void SetData(char v) {
//        data = v;
//    }
//    CNode* GetNext() {
//        return next;
//    }
//    void SetNext(CNode* n) {
//        next = n;
//    }
//};

class INode {
private:
    int data;
    INode* next;
public:
    INode() {
        next = nullptr;
    }
    INode(int v) {
        data = v;
        next = nullptr;
    }
    int GetData() {
        return data;
    }
    void SetData(int v) {
        data = v;
    }
    INode* GetNext() {
        return next;
    }
    void SetNext(INode* n) {
        next = n;
    }
};

//class CLList {
//private:
//    CNode* head;
//    int size;
//    int currentsize;
//public:
//    CLList() {
//        head = nullptr;
//        int size = 10;
//        int currentsize = 0;
//    }
//    bool IsFull() {
//        if (currentsize == size) {
//            return true;
//        }
//        else {
//            return false;
//        }
//    }
//    bool IsEmpty() {
//        if (currentsize == 0) {
//            return true;
//        }
//        else { return false; }
//    }
//    void Insert(char v) {
//        if (IsFull()) {
//            cout << "Stack is full. Can't enter new value.\n";
//            return;
//        }
//        CNode* newCNode = new CNode(v);
//        if (head == nullptr) {
//            head = newCNode;
//            return;
//        }
//        newCNode->SetNext(head);
//        head = newCNode;
//        currentsize++;
//    }
//    void Delete() {
//        if (IsEmpty()) {
//            cout << "The stack is empty, can't pop.\n";
//            return;
//        }
//        CNode* temp = head;
//        head = head->GetNext();
//        delete temp;
//        currentsize--;
//    }
//    void Display() {
//        if (IsEmpty()) {
//            cout << "The stack is empty, nothing to display.\n";
//            return;
//        }
//        CNode* current = head;
//        cout << "Displaying the contents of the stack:\n";
//        while (current == nullptr) {
//            cout << current->GetData() << "\t";
//            current = current->GetNext();
//        }
//        cout << endl;
//    }
//    int size() {
//        return currentsize;
//    }
//    char ReturnHead()  {
//        return head->GetData();
//    }
//    CNode* headAddress() {
//        return head;
//    }
//};

class ILList {
public:
    INode* head;
    int size;
    int currentsize;
public:
    ILList() {
        head = nullptr;
        int size = 10;
        int currentsize = 0;
    }
    bool IsFull() {
        if (currentsize == size) {
            return true;
        }
        else {
            return false;
        }
    }
    bool IsEmpty() {
        if (currentsize == 0) {
            return true;
        }
        else { return false; }
    }
    void Insert(int v) {
        if (IsFull()) {
            cout << "Stack is full. Can't enter new value.\n";
            return;
        }
        INode* newINode = new INode(v);
        if (head == nullptr) {
            head = newINode;
            currentsize++;
            return;
        }
        newINode->SetNext(head);
        head = newINode;
        currentsize++;
    }
    void Delete() {
        if (IsEmpty()) {
            cout << "The stack is empty, can't pop.\n";
            return;
        }
        INode* temp = head;
        head = head->GetNext();
        delete temp;
        currentsize--;
    }
    void Display() {
        if (IsEmpty()) {
            cout << "The stack is empty, nothing to display.\n";
            return;
        }
        INode* current = head;
        cout << "Displaying the contents of the stack:\n";
        while (current == nullptr) {
            cout << current->GetData() << "\t";
            current = current->GetNext();
        }
        cout << endl;
    }
    int Ssize() {
        return currentsize;
    }
    int ReturnHead() {
        return head->GetData();
    }
    INode* headAddress() {
        return head;
    }
};

//class CStack {
//private:
//    CNode* top;
//public:
//    CLList l1;
//    CStack() {
//        top = nullptr;
//    }
//    void Pop() {
//        l1.Delete();
//        top = l1.headAddress();
//    }
//    void Push(char v) {
//        l1.Insert(v);
//        top = l1.headAddress();
//    }
//    char Peek() {
//        return (l1.ReturnHead());
//    }
//    void Display() {
//        l1.Display();
//    }
//};

class IStack {
private:
    INode* top;
public:
    ILList l1;
    void Pop() {
        l1.Delete();
        top = l1.headAddress();
    }
    void Push(int v) {
        l1.Insert(v);
        top = l1.headAddress();
    }
    int Peek() {
        return (l1.ReturnHead());
    }
    void Display() {
        l1.Display();
    }
};

void InfixtoPostfix(string a) {
    string postfix;

}

string DecimaltoBinary(int v) {
    IStack s1;
    string bin = "";
    
    if (v == 0) {
        bin = '0';
        return bin;
    }
    int r;
    while (v != 0) {
        r = v % 2;
        s1.Push(r);
        v = v / 2;
    }
    s1.Push(v);
    INode* current = s1.l1.headAddress();
    while (current != nullptr) {
        bin += bin;
        current = current->GetNext();
    }
    return bin;
}

int main()
{
    cout << "Converting decimal number 45 to binary = " << DecimaltoBinary(15);

    return 0;
}