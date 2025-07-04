// avl means Adelson, Velsky and Landis since these dudes came up with AVL trees
// each node has a balance factor, which is the difference between its left and right subtree, a node is balanced if this factor is -1 or 0 or 1
// so whenever the factor is other then -1 0 and 1, that node is unbalanced, so we must balance it
// we perform rotations in order to balance the tree, there are 4 types of rotations, left right and double right and double left rotations
// if we do insertion or deletion, we might mess up the balance and therefore we might need to do rotations inside those methods as well
// left right is also known as double right
// right left is also known as double left


// rotation explanations
// left rotation: if the right subtree has an imbalance, as in the balance factor is not -1 0 or 1. lets take an example
                                                                                                                //         1
                                                                                                                //          \
                                                                                                                //           2
                                                                                                                //            \
                                                                                                                //             3
// that is a right imbalance, so we do a left rotation like this
                                                            //          2
                                                            //         / \
                                                            //        1   3     the middle node becomes the root and the previous root moves to the left child spot

// right rotation: if the left subtree is imbalanced like this
                                                        //         1
                                                        //        /
                                                        //       2
                                                        //      /               we will do the almost exact same thing, the middle node becomes root and the original root is the right child 
                                                        //     3    
                                                        //            2
                                                        //           / \
                                                        //          3   1


// in left-right rotation, first we do left rotation and then we do right back to back, for instance
                                                                                                                //         1
                                                                                                                //        / 
                                                                                                                //       2    
                                                                                                                //        \      
                                                                                                                //         3   
                                                                                                                // doing left rotation on 2
                                                                                                                //         1
                                                                                                                //        / 
                                                                                                                //       3  
                                                                                                                //      /
                                                                                                                //     2
                                                                                                                // doing right rotation
                                                                                                                //         3
                                                                                                                //        / \
                                                                                                                //       2   1


// in right-left rotation, first do right rotation and then left, for example
                                                                                                                //         1
                                                                                                                //          \
                                                                                                                //           2 
                                                                                                                //          /    
                                                                                                                //         3   
                                                                                                                // doing right rotation on 2
                                                                                                                //         1
                                                                                                                //          \
                                                                                                                //           3
                                                                                                                //            \
                                                                                                                //             2 
                                                                                                                // doing left rotation
                                                                                                                //         3
                                                                                                                //        / \
                                                                                                                //       1   2


                //T1, T2 and T3 are subtrees of the tree, rooted with y (on the left side) or x (on the right side)     
                //      
                //     y                               x
                //    / \     Right Rotation          /  \
                //   x   T3   - - - - - - - >        T1   y 
                //  / \       < - - - - - - -            / \
                // T1  T2     Left Rotation            T2  T3
                // the step is the same here, we move x to root and y to right child spot, but, x has a right child too in this case
                // so we must remember that the right child of x will become the left child of the new right child of x (which is y)
                // so it was the right child of x but now it would be the left child of y
                // 
                //Keys in both of the above trees follow the following order 
                //keys(T1) < key(x) < keys(T2) < key(y) < keys(T3)
                //So BST property is not violated anywhere.



#include <iostream>
using namespace std;

// class to represent one node of a BST, each node has 2 pointers and one data element
class TreeNode {
public:
    int data;
    TreeNode* left;
    TreeNode* right;
    int height; // this is the additional data member we need for the avl
    
    // Constructor to initialize data and pointers
    TreeNode(int value) {
        data = value;   
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};


    int getHeight(TreeNode* node) {
        if (node == nullptr) return 0;
        return node->height;
    }
    int getBalanceFactor(TreeNode* node) {
        if (node == nullptr) return 0;
        return getHeight(node->left) - getHeight(node->right); 
    }
    void updateHeight(TreeNode* node) {
    if (node == nullptr) return;
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
}



// Function to perform left rotation
TreeNode* leftRotate(TreeNode* y) {
    TreeNode* x = y->right;
    TreeNode* T2 = x->left;
    
    // Perform rotation
    x->left = y;
    y->right = T2;
    
    // Update heights
    updateHeight(y);
    updateHeight(x);
    
    // Return new root
    return x;
}

// Function to perform right rotation
TreeNode* rightRotate(TreeNode* x) {
    TreeNode* y = x->left;
    TreeNode* T2 = y->right;
    
    // Perform rotation
    y->right = x;
    x->left = T2;
    
    // Update heights
    updateHeight(x);
    updateHeight(y);
    
    // Return new root
    return y;
}

// rules, if balance factor > 1 ; imbalance exists in left subtree

// we start off the insertion method just like in BST, simple if cases and recursion on the left or right subtree depending on condition
// but insertion might cause imbalance, so we might need to rotate, there are 4 possible cases for the rotations

// left left case: here, the left subtree taller then the right, the balance factor would be more then 1, and balance factor of the left child is also greater or equal to 0
// we balance this scenario using a simple right rotation

//T1, T2, T3 and T4 are subtrees.
//         z       right - left = balance factor = 2-0 = 2                        y 
//        / \                                                                   /   \
//       y   T4                                      Right Rotate (z)          x      z
//      / \                                          - - - - - - - - ->      /  \    /  \ 
//     x   T3                                                               T1  T2  T3  T4
//    / \                                
//  T1   T2                                

// left right rotate: again balance factor > 1 so gotta fix left subtree, but balance factor of left child is less then 0
// to balance the tree, we need a left rotation and then a right rotation

//     z  2-0 = 2                                                z                           x
//    / \                                                      /   \                        /  \ 
//   y   T4                            Left Rotate (y)        x    T4  Right Rotate(z)    y      z
//  / \                                - - - - - - - - ->    /  \      - - - - - - - ->  / \    / \
//T1   x                                                    y    T3                    T1  T2 T3  T4
//    / \                                                  / \
//  T2   T3 

// right right rotate:

//  z                                y
// /  \                            /   \ 
//T1   y     Left Rotate(z)       z      x
//    /  \   - - - - - - - ->    / \    / \
//   T2   x                     T1  T2 T3  T4
//       / \
//     T3  T4


// right left rotate:

//   z                            z                            x
//  / \                          / \                          /  \ 
//T1   y   Right Rotate (y)    T1   x      Left Rotate(z)   z      y
//    / \  - - - - - - - - ->     /  \   - - - - - - - ->  / \    / \
//   x   T4                      T2   y                  T1  T2  T3  T4
//  / \                              /  \
//T2   T3                           T3   T4

// Function to insert a new node into the AVL tree
TreeNode* insert(TreeNode* root, int value) {
    if (root == nullptr) {
        return new TreeNode(value);
    }
    
    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    } else { // Duplicate keys are not allowed
        return root;
    }
    
    // Update height of the current node
    updateHeight(root);
    
    // Get the balance factor of the current node
    int balance = getBalanceFactor(root);
    
    // Perform rotations if needed to balance the tree
    // Left Left Case
    if (balance > 1 && value < root->left->data) {
        return rightRotate(root);
    }
    // Right Right Case
    if (balance < -1 && value > root->right->data) {
        return leftRotate(root);
    }
    // Left Right Case
    if (balance > 1 && value > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    // Right Left Case
    if (balance < -1 && value < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    
    return root;
}

int main () {





return 0;
}