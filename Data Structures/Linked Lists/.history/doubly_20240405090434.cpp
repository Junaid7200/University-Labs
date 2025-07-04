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
Public:
    Node* First = nullptr;  
    Doubly(){
        First->SetPrev(NULL);
        First->SetNext(NULL);
    }
    
};


int main(){
    return 0;
}