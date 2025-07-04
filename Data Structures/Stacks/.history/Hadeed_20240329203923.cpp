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
       if(isfull()){
        cout<<"Your stack is full!";
        return;
       }
       else{
        Array[Top++] = num;
       }
    }
    void pop(){
      if(isEmpty()){
        cout<<"Cannot pop. Your stack is already Empty!";
        return;
      }
      else{
        Top--;
      }
    }
    void size(){
        cout<<"Size of your stack is: "<<Top<<endl;
    }
    void Display(){
      for(int i=Top-1; i>=0; i--){
        cout<<Array[i]<<endl;
      }
    }

};

int main () {

stack S1;
S1.pop();
cout<<"====================================="<<endl;
S1.push(1);
S1.push(2);
S1.push(3);
S1.push(4);
S1.push(5);
S1.push(7);

S1.Display();
cout<<"====================================="<<endl;

S1.pop();
S1.pop();
S1.pop();

S1.Display();

return 0;
}