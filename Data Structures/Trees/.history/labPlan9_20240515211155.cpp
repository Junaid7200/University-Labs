#include <iostream>
using namespace std;


class Treenode {
    public:
    int data;
    Treenode* left;
    Treenode* right;
    Treenode () {}
    Treenode (int d) {data = d;}

};

Treenode* Insert (Treenode* root, int data) {
    if (root == nullptr) {
        return new Treenode(data);
    }
}


int main () {





return 0;
}