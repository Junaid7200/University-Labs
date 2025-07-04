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
Treenode* target = Search(root, data);

if ( target == nullptr) {
    cout << "Value you are trying to delete does not exist" << endl;
    return root;
}
if (target->left == nullptr) {
    Treenode* temp = target;
    target = target->right;
    delete temp;
    return target;
}
else if (target->right == nullptr) {
    Treenode* temp = target;
    target = target->left;
    delete temp;
    return target;
}
else {
    Treenode* Successor = InorderSuccessor(target->right);
  Treenode* temp = target->right;  // Store the successor node
    target->data = Successor->data;
  target->right = Delete(target->right, Successor->data);  // Modify target->right here
  delete temp;  // Now delete the original successor node
    return root;
}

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
    
    Delete(root, 10);

    InorderTraversal(root);






return 0;
}