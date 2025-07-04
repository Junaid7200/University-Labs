#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// used mainly with databases, its a self balancing tree that can maintain sorted data
// a node in b tree can have more then 2 children so its not binary

// Node Structure: Each node contains a certain number of keys and children pointers.
// Order: A B-tree of order m has the following properties:
// Each node has at most m children.
// Each internal node has at least ceil(m/2) children.
// Each node (except the root) has at least ceil(m/2) - 1 keys.
// The root has at least 2 children if it is not a leaf node.
// All leaves appear on the same level.
// Key Constraints: Keys within a node are stored in a sorted order.
// Height: The height of the B-tree is kept low by balancing, ensuring that search, insert, and delete operations remain efficient
int main () {


#include <iostream>


using namespace std;

class BTreeNode {
public:
    vector<int> keys;
    vector<BTreeNode*> children;
    bool isLeaf;

    BTreeNode(bool isLeaf) : isLeaf(isLeaf) {}

    void insertNonFull(int key, int t);
    void splitChild(int i, BTreeNode* y, int t);
    void traverse();
    BTreeNode* search(int key);

    friend class BTree;
};

class BTree {
public:
    BTreeNode* root;
    int t; // Minimum degree (defines the range for number of keys)

    BTree(int t) : t(t) {
        root = new BTreeNode(true);
    }

    void insert(int key);
    void traverse() {
        if (root != nullptr) root->traverse();
    }

    BTreeNode* search(int key) {
        return (root == nullptr) ? nullptr : root->search(key);
    }
};

void BTreeNode::traverse() {
    int i;
    for (i = 0; i < keys.size(); i++) {
        if (!isLeaf) children[i]->traverse();
        cout << " " << keys[i];
    }
    if (!isLeaf) children[i]->traverse();
}

BTreeNode* BTreeNode::search(int key) {
    int i = 0;
    while (i < keys.size() && key > keys[i]) i++;
    if (i < keys.size() && keys[i] == key) return this;
    if (isLeaf) return nullptr;
    return children[i]->search(key);
}

void BTree::insert(int key) {
    if (root->keys.size() == 2 * t - 1) {
        BTreeNode* s = new BTreeNode(false);
        s->children.push_back(root);
        s->splitChild(0, root, t);
        int i = 0;
        if (s->keys[0] < key) i++;
        s->children[i]->insertNonFull(key, t);
        root = s;
    } else {
        root->insertNonFull(key, t);
    }
}

void BTreeNode::insertNonFull(int key, int t) {
    int i = keys.size() - 1;
    if (isLeaf) {
        keys.push_back(0);
        while (i >= 0 && keys[i] > key) {
            keys[i + 1] = keys[i];
            i--;
        }
        keys[i + 1] = key;
    } else {
        while (i >= 0 && keys[i] > key) i--;
        if (children[i + 1]->keys.size() == 2 * t - 1) {
            splitChild(i + 1, children[i + 1], t);
            if (keys[i + 1] < key) i++;
        }
        children[i + 1]->insertNonFull(key, t);
    }
}

void BTreeNode::splitChild(int i, BTreeNode* y, int t) {
    BTreeNode* z = new BTreeNode(y->isLeaf);
    z->keys.resize(t - 1);
    for (int j = 0; j < t - 1; j++) z->keys[j] = y->keys[j + t];
    if (!y->isLeaf) {
        z->children.resize(t);
        for (int j = 0; j < t; j++) z->children[j] = y->children[j + t];
    }
    y->keys.resize(t - 1);
    children.insert(children.begin() + i + 1, z);
    keys.insert(keys.begin() + i, y->keys[t - 1]);
}

int main() {
    BTree t(3); // A B-Tree with minimum degree 3

    t.insert(10);
    t.insert(20);
    t.insert(5);
    t.insert(6);
    t.insert(12);
    t.insert(30);
    t.insert(7);
    t.insert(17);

    cout << "Traversal of the constructed tree is ";
    t.traverse();

    int key = 6;
    (t.search(key) != nullptr) ? cout << "\nPresent" : cout << "\nNot Present";

    key = 15;
    (t.search(key) != nullptr) ? cout << "\nPresent" : cout << "\nNot Present";

    return 0;
}



return 0;
}