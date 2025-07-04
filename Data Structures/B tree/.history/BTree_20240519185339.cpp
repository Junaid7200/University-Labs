#include <iostream>
#include <vector>
using namespace std;

// Definition of a B-tree node
class BTreeNode {
public:
    vector<int> keys;           // A vector to store keys
    vector<BTreeNode*> children; // A vector to store child pointers
    bool isLeaf;                // Boolean to check if node is a leaf

    // Constructor to initialize the node as leaf or non-leaf
    BTreeNode(bool isLeaf) {this->isLeaf = isLeaf; }

    // Function to traverse all nodes in a subtree rooted with this node
    void traverse() {
        // Traverse all keys and children
        for (size_t i = 0; i < keys.size(); i++) {
            // If this is not a leaf, traverse the subtree rooted with child[i]
            if (!isLeaf) children[i]->traverse();
            // Print the key
            cout << " " << keys[i];
        }
        // Print the subtree rooted with the last child
        if (!isLeaf) children[keys.size()]->traverse();
    }

    // Function to search a key in the subtree rooted with this node
    BTreeNode* search(int key) {
        // Find the first key greater than or equal to key
        size_t i = 0;
        while (i < keys.size() && key > keys[i]) i++;
        // If the found key is equal to key, return this node
        if (i < keys.size() && keys[i] == key) return this;
        // If the key is not found here and this is a leaf node
        if (isLeaf) return nullptr;
        // Go to the appropriate child
        return children[i]->search(key);
    }

    // Function to insert a new key in the subtree rooted with this node
    // The node must be non-full when this function is called
    void insertNonFull(int key, int t) {
        int i = keys.size() - 1; // Initialize index as index of rightmost element
        // If this is a leaf node
        if (isLeaf) {
            // Insert the new key at the correct position
            keys.push_back(0); // Create space for the new key
            while (i >= 0 && keys[i] > key) {
                keys[i + 1] = keys[i];
                i--;
            }
            keys[i + 1] = key;
        } else { // If this node is not a leaf
            // Find the child which is going to have the new key
            while (i >= 0 && keys[i] > key) i--;
            // Check if the found child is full
            if (children[i + 1]->keys.size() == 2 * t - 1) {
                // If the child is full, then split it
                splitChild(i + 1, children[i + 1], t);
                // After split, the middle key of children[i+1] goes up and children[i+1] is split into two
                // See which of the two is going to have the new key
                if (keys[i + 1] < key) i++;
            }
            children[i + 1]->insertNonFull(key, t);
        }
    }

    // A utility function to split the child y of this node
    // Note that y must be full when this function is called
    void splitChild(int i, BTreeNode* y, int t) {
        // Create a new node which is going to store (t-1) keys of y
        BTreeNode* z = new BTreeNode(y->isLeaf);
        z->keys.resize(t - 1);
        // Copy the last (t-1) keys of y to z
        for (int j = 0; j < t - 1; j++) z->keys[j] = y->keys[j + t];
        // Copy the last t children of y to z
        if (!y->isLeaf) {
            z->children.resize(t);
            for (int j = 0; j < t; j++) z->children[j] = y->children[j + t];
        }
        // Reduce the number of keys in y
        y->keys.resize(t - 1);
        // Since this node is going to have a new child, create space for new child
        children.insert(children.begin() + i + 1, z);
        // A key of y will move to this node. Find the location of new key and move all greater keys one space ahead
        keys.insert(keys.begin() + i, y->keys[t - 1]);
    }
};

// Definition of B-tree
class BTree {
public:
    BTreeNode* root; // Pointer to the root node
    int t;           // Minimum degree

    // Constructor to initialize the tree with minimum degree
    BTree(int t) : t(t) {
        root = new BTreeNode(true);
    }

    // Function to traverse the tree
    void traverse() {
        if (root != nullptr) root->traverse();
    }

    // Function to search a key in the tree
    BTreeNode* search(int key) {
        return (root == nullptr) ? nullptr : root->search(key);
    }

    // Function to insert a new key in the tree
    void insert(int key) {
        // If the tree is empty
        if (root->keys.size() == 2 * t - 1) {
            // Allocate memory for new root
            BTreeNode* s = new BTreeNode(false);
            // Make old root as child of new root
            s->children.push_back(root);
            // Split the old root and move a key to the new root
            s->splitChild(0, root, t);
            // New root has two children now. Decide which of the two children is going to have the new key
            int i = 0;
            if (s->keys[0] < key) i++;
            s->children[i]->insertNonFull(key, t);
            // Change root
            root = s;
        } else { // If the tree is not empty
            root->insertNonFull(key, t);
        }
    }
};

int main() {
    // Create a B-tree with minimum degree 3
    BTree t(3);

    // Insert keys
    t.insert(10);
    t.insert(20);
    t.insert(5);
    t.insert(6);
    t.insert(12);
    t.insert(30);
    t.insert(7);
    t.insert(17);

    // Print traversal of the B-tree
    cout << "Traversal of the constructed tree is ";
    t.traverse();

    // Search for a key in the B-tree
    int key = 6;
    (t.search(key) != nullptr) ? cout << "\nPresent" : cout << "\nNot Present";

    key = 15;
    (t.search(key) != nullptr) ? cout << "\nPresent" : cout << "\nNot Present";

    return 0;
}
