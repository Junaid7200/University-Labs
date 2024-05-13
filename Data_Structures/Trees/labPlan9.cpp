#include <iostream>
#include <queue>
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
    if (root == nullptr) {
        cout << "Value you are trying to delete does not exist" << endl;
        return root;
    }

    if (data < root->data) {
        root->left = Delete(root->left, data);
    } else if (data > root->data) {
        root->right = Delete(root->right, data);
    } else {
        // Node with only one child or no child
        if (root->left == nullptr) {
            Treenode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Treenode* temp = root->left;
            delete root;
            return temp;
        }

        Treenode* successor = InorderSuccessor(root->right);
        root->data = successor->data;
        root->right = Delete(root->right, successor->data);
    }
    return root;
}



void LevelOrderTraversal(Treenode* root) {
    if (root == nullptr) return;
    queue<Treenode*> q;
    q.push(root);
    while (!q.empty()) {
        Treenode* temp = q.front();
        q.pop();
        cout << temp->data << " ";
        if (temp->left != nullptr) q.push(temp->left);
        if (temp->right != nullptr) q.push(temp->right);

    }
}


Treenode* FindMin(Treenode* root) {
    if (root == nullptr) return nullptr;
    Treenode* min = root;
    while (min->left != nullptr) {
        min = min->left;
    }
    cout << "Minimum val in tree is: " << min->data << endl;  
    return min;
}


Treenode* FindMax(Treenode* root) {
    if (root == nullptr) return nullptr;
    Treenode* max = root;
    while (max->right != nullptr) {
        max = max->right;
    }
    cout << "Maximum val in tree is: " << max->data << endl;  
    return max;
}



int main () {

    Treenode* root = nullptr;
    root = Insert(root, 10);
    Insert(root, 2);
    Insert(root, 15);
    Insert(root, 1);
    Insert(root, 3);
    FindMax(root);

    FindMin(root);
    LevelOrderTraversal(root);
    InorderTraversal(root);
    
    Delete(root, 1);

    InorderTraversal(root);






return 0;
}