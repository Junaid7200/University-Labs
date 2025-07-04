#include <iostream>
using namespace std;
const int Size = 5;
class stack{
    
    int Array[Size];
    int Top;
    public: 
    stack(){
        Top = 0;   
    }
    bool isfull(){
        if(Top == Size)
        return true;
        else
        return false;
    }
    bool isEmpty(){
        if(Top == 0)
        return true;
        else
        return false;
    }
    void push(int num){
    
    }

};

int main () {





return 0;
}