#include <iostream>
using namespace std;


// Define a class for the tree node
class TreeNode {
public:
    int data;
    TreeNode* left;
    TreeNode* right;
    
    // Constructor to initialize data and pointers
    TreeNode(int value) {
        data = value;   
        left = nullptr;
        right = nullptr;
    }
};

// Function to insert a new node into the binary tree
TreeNode* insert(TreeNode* root, int value) {
    // If the tree is empty, create a new node as the root
    if (root == nullptr) {
        return new TreeNode(value);
    }
    
    // Otherwise, recursively insert into the left or right subtree
    if (value < root->data) {
        root->left = insert(root->left, value);
    } else {
        root->right = insert(root->right, value);
    }
    
    return root;
}

// Function to perform inorder traversal of the binary tree
void inorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        inorderTraversal(root->left);
        cout << root->data << " ";
        inorderTraversal(root->right);
    }
}

void preorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        cout << root->data << " ";     // Step 1: Visit current (root) node
        preorderTraversal(root->left); // Step 2: Traverse left subtree
        preorderTraversal(root->right);// Step 3: Traverse right subtree
    }
}


void postorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        postorderTraversal(root->left);  // Step 1: Traverse left subtree
        postorderTraversal(root->right); // Step 2: Traverse right subtree
        cout << root->data << " ";       // Step 3: Visit current (root) node
    }
}


int main() {
    // Create an empty binary tree
    TreeNode* root = nullptr;
    
    // Insert some values into the binary tree
root = insert(root, 10);
cout << root-> data << endl;
root = insert(root, 2); 
cout << root-> data << endl;

root = insert(root, 1); 
cout << root-> data << endl;

root = insert(root, 3); 
root = insert(root, 4); 
root = insert(root, 6); 
root = insert(root, 5); 
root = insert(root, 15);
root = insert(root, 12);
root = insert(root, 11);
root = insert(root, 13);
root = insert(root, 20);

//              the tree would look like this after insertion
                //          10
                //        /    \            
                //       /      \
                //     2         15
                //    / \        /  \
                //   1   3      12   20
                //        \     / \
                //         4   11  13
                //          \
                //           6
                //          /
                //         5



        
    // Perform inorder traversal to display the elements of the tree
    cout << "Inorder Traversal: ";
    inorderTraversal(root);
    cout << endl;
    cout << "Preorder Traversal: ";
    preorderTraversal(root);
    cout << endl << "Postorder Traversal: ";
    postorderTraversal(root);
    return 0;
}
