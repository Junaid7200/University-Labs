

#include <iostream>
#include <vector>


using namespace std;

// simply put, bst mein 2 nodes max the hrr parent ke, n-ary tree mein n number of nodes ho sakte hain

//       A
//     / | \
//    B  C  D
//   /|\  
//  E F G


// basic concept is that we have the Node class as usual but now instead of left and right node pointer only, it has a vector full of node pointers, bcz we now have n number of children, not just 2


// this is the node class
class Node {
public:
    char data;  // this is the data variable just like we learnt in bst
    vector<Node*> children; // Vector to store node pointers that point to the children of the root

    // Constructor
    Node(char val) {data = val;}

    // Destructor to free memory
    ~Node() {
        for (Node* child : children) {
            delete child;
        }
    }
};




// here is the second class, this would represent the tree itself. it would have the main root and the methods for the tree

class NaryTree {
private:
    Node* root;  // simple node pointer that represents our main root

public:
    // Constructor
    NaryTree(char val) {
        root = new Node(val);
    }

    // Destructor to free memory
    ~NaryTree() {
        delete root;
    }

    // Function to add a child node to a parent node
    
    void addChild(Node* parent, char val) {
        Node* newNode = new Node(val);
        parent->children.push_back(newNode);
    }

    // Function to get the root node
    Node* getRoot() {
        return root;
    }
};

int main() {
    // Create a ternary tree
    NaryTree tree('A');
    Node* root = tree.getRoot();
    tree.addChild(root, 'B');
    tree.addChild(root, 'C');
    tree.addChild(root, 'D');
    tree.addChild(root->children[0], 'E');
    tree.addChild(root->children[0], 'F');
    tree.addChild(root->children[0], 'G');

    // Display the tree structure
    cout << "Example Ternary Tree:\n";
    cout << "       A\n";
    cout << "     / | \\\n";
    cout << "    B  C  D\n";
    cout << "   /|\\  \n";
    cout << "  E F G\n";

    return 0;
}
