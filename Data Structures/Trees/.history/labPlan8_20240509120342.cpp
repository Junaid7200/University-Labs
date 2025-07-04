#include <iostream>
using namespace std;


class TreeNode {
public:
    int data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int value) {
        data = value;   
        left = nullptr;
        right = nullptr;
    }
    void setData(int d) {data = d;}
    void setLeft(TreeNode* l){left = l;}
    void setright(TreeNode* r){right = r;}
    int getData() {return data;}
    TreeNode* getLeft() {return left;}
    TreeNode* getRight() {return right;}
    bool isLeaf(TreeNode* node){
        if (node->right == nullptr && node->left == nullptr) {
            return true;
        }
        else {
            return false;
        }
    }
};


TreeNode* insert(TreeNode* root, int value) {
    // if the root passed into the method is null then we make a new node using our parameterized constructor and return that
    if (root == nullptr) {
        return new TreeNode(value);
    }
    
    // if the value provided is less or greater then root, then this block executes, we start recursion and look for the node that points to null, when we find it, the above if condition would be met and the new node will be created
    if (value < root->data) {
        root->left = insert(root->left, value);
    } else {
        root->right = insert(root->right, value);
    }
    
    return root;
}


void inorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        inorderTraversal(root->left);
        cout << root->data << " ";
        inorderTraversal(root->right);
    }
}

void preorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        cout << root->data << " ";     
        preorderTraversal(root->left); 
        preorderTraversal(root->right);
    }
}

void postorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        postorderTraversal(root->left);  
        postorderTraversal(root->right); 
        cout << root->data << " ";       
    }
}




int main() {
    // Create an empty binary tree
    TreeNode* root = nullptr;

// inserting values into the tree
root = insert(root, 10);
insert(root, 2); 
insert(root, 1); 
insert(root, 3); 
insert(root, 4); 
insert(root, 6); 
insert(root, 5); 
insert(root, 15);
insert(root, 12);
insert(root, 11);
insert(root, 13);
insert(root, 20);



// cout << root -> data << endl;
// deleteNode(root, 20);
// cout << root -> data << endl;
// deleteNode(root, 1);
// cout << root -> data << endl;
// deleteNode(root, 2);
// cout << root -> data << endl;
// deleteNode(root, 6);
// cout << root -> data << endl;
// deleteNode(root, 10);
// cout << root -> data << endl;
// deleteNode(root, 11);
// cout << root -> data << endl;
// deleteNode(root, 12);
// cout << root -> data << endl;


//              the tree would look like this after insertion
                //          10
                //        /    \            
                //       /      \
                //     2         15
                //    / \        / \
                //   1   3      12  20
                //        \     / \
                //         4   11  13
                //          \
                //           6
                //          /
                //         5



    
    cout << "Inorder Traversal: ";
    inorderTraversal(root);
    cout << endl;
    cout << "Preorder Traversal: ";
    preorderTraversal(root);
    cout << endl << "Postorder Traversal: ";
    postorderTraversal(root);
    cout << endl << "Levelorder Traversal: ";
    levelOrderTraversal(root);
    return 0;
}
