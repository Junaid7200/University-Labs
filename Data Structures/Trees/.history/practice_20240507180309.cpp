#include <iostream>
#include <queue>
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




// Function for level-order traversal
void levelOrderTraversal(TreeNode* root) {
    if (root == nullptr) return;

    // Create a queue to store nodes at each level
    queue<TreeNode*> q;
    // Enqueue the root node
    q.push(root);

    // Traverse the tree level by level
    while (!q.empty()) {
        // Dequeue a node and visit it
        TreeNode* current = q.front();
        q.pop();
        cout << current->data << " ";

        // Enqueue the left child (if exists)
        if (current->left != nullptr) {
            q.push(current->left);
        }
        // Enqueue the right child (if exists)
        if (current->right != nullptr) {
            q.push(current->right);
        }
    }
}





int main() {
    // Create an empty binary tree
    TreeNode* root = nullptr;

// Insert some values into the binary tree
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
    cout << endl << "Levelorder Traversal: ";
    levelOrderTraversal(root);
    return 0;
}
