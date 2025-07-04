#include <iostream>
using namespace std;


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