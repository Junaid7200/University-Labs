// linklistlab4.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
using namespace std;
class Node {
private:
    int data;
    Node* Next;

public:
   
    Node() {
        
    }
    int Getdata() {
        return data;
    }
    Node* Getnext() {
        return Next;
    }
    void setdata(int val) {
        data = val;
    }
    void setnext(Node* next){
           Next = next;
    }
};

class list {
private:
    Node* startLocation;
public:
    list() {
        startLocation = NULL;
    }
    void Print() {
        
        Node* tempNode = startLocation;
        if (tempNode == NULL) {         // if list is empty
            cout << "The List is empty\n";
            return;
        }
        while (tempNode != NULL) {
        //if there are just one element
            cout << tempNode->Getdata() << "-> NULL\n";
            tempNode = tempNode->Getnext();
        }
       
            
        }

    
    void insert(int val) {
        Node* new_node = new Node();
        new_node->setdata(val);
        new_node->setnext(NULL); // Set the next pointer of new_node to NULL initially

        if (startLocation == NULL) { // If list is empty, set startLocation to new_node
            startLocation = new_node;
            return;
        }

        Node* temp = startLocation;
        while (temp->Getnext() != NULL) {
            temp = temp->Getnext();
        }
        temp->setnext(new_node); // Set the next pointer of the last node to new_node
    }
   // void insert(int val) {
   //     Node* new_node = new Node();
   //     new_node->setdata(val);
   //     new_node->setnext(NULL);
   //     Node* temp = startLocation;

   //     if (temp == NULL) {
   //         temp = new_node;
   //         return;
   //     }
   //     temp = startLocation;
   //     //new_node->setnext(startLocation);
   //     while (temp->Getnext() != NULL) {
   //             temp = temp->Getnext();
   //         }

   //         temp->setnext(new_node);
   //    
   //}
};

int main()
{
    
    list list1 =  list();
    list1.insert(10);
    list1.insert(20);
    list1.insert(30);
    list1.insert(40);
    list1.Print();
}