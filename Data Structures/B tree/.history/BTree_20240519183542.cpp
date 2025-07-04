#include <iostream>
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





return 0;
}