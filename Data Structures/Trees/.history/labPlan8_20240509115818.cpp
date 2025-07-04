#include <iostream>
using namespace std;


// class to represent one node of a BST, each node has 2 pointers and one data element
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