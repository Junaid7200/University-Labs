#include <iostream>
using namespace std;

class Treenode {
    public:
        int data;
        Treenode *left;
        Treenode *right;


        Treenode(int d) {
            data = d;
            left = nullptr;
            right = nullptr;
        }
        Treenode(){}


        int GetData()  {return data;}
        Treenode* GetLeft() {return left;}
        Treenode* GetRight() {return right;}
        void SetLeft(Treenode* n) { left = n;}
        void SetRight(Treenode* n) { left = n;}





};


        Treenode* Insert(Treenode* root, int value) {
            if ( root == nullptr) {
                return new Treenode(value);
                }

            if (value < root->data) {
                root->left = Insert(root->left, value);
            }
            else  {
                root->right = Insert(root->right, value);
            }

            return root;
        }

        void PreOrder(Treenode* root) {
            if (root != nullptr) {
            cout << root->data << " ";
            PreOrder(root->left);
            PreOrder(root->right);
            }
        }




int main () {

Treenode* root = nullptr;
root = Insert(root, 10);
Insert(root, 2);
Insert(root, 15);




PreOrder(root);






return 0;
}