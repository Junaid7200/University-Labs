#include <iostream>
using namespace std;


class Treenode {
    public:
    int data;
    Treenode* left;
    Treenode* right;
    Treenode () {}
    Treenode (int d) {data = d; left = nullptr; right = nullptr;}

};

Treenode* Insert (Treenode* root, int data) {
    if (root == nullptr) {
        return new Treenode(data);
    }

    if ( data > root->data) {
        root->right = Insert(root->right, data);
    }
    else {
        root->left = Insert(root->left, data);
    }

    return root;
}


Treenode* Search (Treenode* root, int data) {
    if (root == nullptr) {
        return root;
    }
    if (root->data == data) {
        cout << "Searched value found" << endl;
        return root;
        }
    if (data > root->data) {
        return Search(root->right, data);
    }
    else {
        return Search(root->left, data);
    }
}


void InorderTraversal(Treenode* root) {
    if (!root) {
        InorderTraversal(root->left);
        cout << root->data << " ";
        InorderTraversal(root->right);
    }
}



int main () {

    Treenode* root = nullptr;
    root = Insert(root, 10);
    cout << root->data;
    Insert(root, 2);
    cout << root->data << endl;
    root = Insert(root, 15);
    cout << root->data << endl;
    root = Insert(root, 1);
    cout << root->data << endl;

    root = Insert(root, 3);
    cout << root->data << endl;


    InorderTraversal(root);






return 0;
}