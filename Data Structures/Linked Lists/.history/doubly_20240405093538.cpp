using namespace std;
#include <iostream>

class Node{
    private:
    int data;
    Node* next;
    Node* prev;
    public:
    Node(){
        prev = nullptr;
        next = nullptr;
    }
    Node(int n){
        data = n;
        next = nullptr;
        prev = nullptr;
    }
    int GetData(){
        return data;
    }
    Node* GetPrev(){
        return prev;
    }
    Node* GetNext()
    {
        return next;
    }   
    void SetData(int v){
        data = v;
    }
    void SetNext(Node* n){
        next = n;
    }
    void SetPrev(Node* p){
        prev = p;
    }
     };

class Doubly{
public:
    Node* First = nullptr;  
    Doubly(){
        First->SetPrev(NULL);
        First->SetNext(NULL);
    }
    void Insert(int v){
        Node* n = new Node(v);
        if(First == NULL){
            n->SetNext(n);
            n->SetPrev(n);
            First =n;
            return;            
        }
        if(First->GetNext() == NULL){
            First->SetNext(n);
            First->SetPrev(n);
            n->SetNext(First);
            n->SetPrev(First);
            return;
        }
        Node* current = First;
        while(current->GetNext() == First){
            current = current->GetNext();
            }


            
                
            current->SetNext(n);
            n->SetPrev(current);
            n->SetNext(First);
            First->SetPrev(n); 
    }
    void Display(){
        Node* n = First;
        cout<<"Data\t\tPrevious\t\t\tCurrent\n";
        do{
            cout<<n->GetData()<<"\t\t"<<n->GetPrev()<<"\t\t"<<n->GetNext()<<endl;
            n = n->GetNext();
             }while(n!=First);
    }
};


int main(){
    Doubly d1;
    d1.Insert(1);
    d1.Insert(2);
    d1.Insert(3);
    d1.Display();



    return 0;
}