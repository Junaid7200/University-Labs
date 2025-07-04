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