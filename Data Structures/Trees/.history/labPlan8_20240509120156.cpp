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

// inorder traversal is simply printing the tree nodes in ascending order, so if we print the left child, then the root and then the right child, then that would be ascending order, so gotta print the entire left subtree, then the original root, then the right subtree. 
void inorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        inorderTraversal(root->left);
        cout << root->data << " ";
        inorderTraversal(root->right);
    }
}
// preorder is when we start off by printing the root, then we print the left child, then the right child, so in a tree, we print the original root first, then the left subtree
// then the right subtree, so root->left->right
void preorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        cout << root->data << " ";     // Step 1: Visit current (root) node
        preorderTraversal(root->left); // Step 2: Traverse left subtree
        preorderTraversal(root->right);// Step 3: Traverse right subtree
    }
}

// post order is when we leave the root till the end, so we first print the entire left subtree, then right subtree, and then we finally print the original root
// remember, the same conditions apply within the tiny left and right subtrees, each group of root, left child and right child can be considered its own tree.
// left->right->root
void postorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        postorderTraversal(root->left);  // Step 1: Traverse left subtree
        postorderTraversal(root->right); // Step 2: Traverse right subtree
        cout << root->data << " ";       // Step 3: Visit current (root) node
    }
}
