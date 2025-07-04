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
    if (root != nullptr) {
        InorderTraversal(root->left);
        cout << root->data << " ";
        InorderTraversal(root->right);
    }
}



// inorder successor 
Treenode* InorderSuccessor(Treenode* root) {
    if (root->left == nullptr) return root;
    Treenode* lefty = root;
    while (lefty && lefty->left != nullptr) {
        lefty = lefty->left;
    }
    return lefty;
}

Treenode* Delete(Treenode* root, int data) {
    // Find the node to be deleted
    Treenode* target = Search(root, data);

    // If the target node is not found, return the root as it is
    if (target == nullptr) {
        cout << "Value you are trying to delete does not exist" << endl;
        return root;
    }

    // Case 1: Target node has no child
    if (target->left == nullptr && target->right == nullptr) {
        delete target;
        return nullptr;
    }

    // Case 2: Target node has only one child
    if (target->left == nullptr) {
        Treenode* temp = target->right;
        delete target;
        return temp;
    }
    if (target->right == nullptr) {
        Treenode* temp = target->left;
        delete target;
        return temp;
    }

    // Case 3: Target node has two children
    // Find the inorder successor
    Treenode* successor = InorderSuccessor(target->right);
    // Copy the successor's data to the target node
    target->data = successor->data;
    // Delete the successor node
    target->right = Delete(target->right, successor->data);

    return root;
}



int main () {

    Treenode* root = nullptr;
    root = Insert(root, 10);
    Insert(root, 2);
    Insert(root, 15);
    Insert(root, 1);
    Insert(root, 3);


    InorderTraversal(root);
    
    Delete(root, 1);

    InorderTraversal(root);






return 0;
}