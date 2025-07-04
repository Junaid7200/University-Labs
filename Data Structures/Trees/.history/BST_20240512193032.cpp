#include <iostream>
#include <queue>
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

// insert method, logic is as follows:
// insert node with both null left and right pointers, then insert on the left or right side of that root depending on condition
// condition in my method is that first value will be root node, then if next value is smaller then it goes to left side into the left subtree
// if value is greater then root then it goes to the right subtree
TreeNode* insert(TreeNode* root, int value) {
    // if the root passed into the method is null then we make a new node using our parameterized constructor and return that
    if (root == nullptr) {
        return new TreeNode(value);
    }
    
    // if the value provided is less or greater then root, then this block executes, we start recursion and look for the node that points to null, when we find it, the above if condition would be met and the new node will be created
    if (value < root->data) {
        root->left = insert(root->left, value);
    } else {
        root->right = insert(root->right, value);
    }
    
    return root;
}

// inorder traversal is simply printing the tree nodes in ascending order, so if we print the left child, then the root and then the right child, then that would be ascending order, so gotta print the entire left subtree, then the original root, then the right subtree. 
void inorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        inorderTraversal(root->left);
        cout << root->data << " ";
        inorderTraversal(root->right);
    }
}
// preorder is when we start off by printing the root, then we print the left child, then the right child, so in a tree, we print the original root first, then the left subtree
// then the right subtree, so root->left->right
void preorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        cout << root->data << " ";     // Step 1: Visit current (root) node
        preorderTraversal(root->left); // Step 2: Traverse left subtree
        preorderTraversal(root->right);// Step 3: Traverse right subtree
    }
}

// post order is when we leave the root till the end, so we first print the entire left subtree, then right subtree, and then we finally print the original root
// remember, the same conditions apply within the tiny left and right subtrees, each group of root, left child and right child can be considered its own tree.
// left->right->root
void postorderTraversal(TreeNode* root) {
    if (root != nullptr) {
        postorderTraversal(root->left);  // Step 1: Traverse left subtree
        postorderTraversal(root->right); // Step 2: Traverse right subtree
        cout << root->data << " ";       // Step 3: Visit current (root) node
    }
}




// we would print level by level here, kinda complicated and not part of the lab plan 
void levelOrderTraversal(TreeNode* root) {  // we got the original root node from the main passed in as an argument
    if (root == nullptr) return;

    // Create a queue to store nodes at each level
    queue<TreeNode*> q;
    // Enqueue the root node
    q.push(root);
    // Traverse the tree level by level using a while loop
    while (!q.empty()) {
        // Dequeue a node and print it and then store its left and right child into the queue until we get both children as nullptr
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


//    Root
//    │
//    ├── Class 5
//    │   │
//    │   ├── English
//    │   │   │
//    │   │   ├── Chapter 1
//    │   │   │   │
//    │   │   │   ├── Question 1
//    │   │   │   │
//    │   │   │   └── Question 2
//    │   │   │
//    │   │   └── Chapter 2
//    │   │       │
//    │   │       └── Question 3
//    │   │
//    │   ├── Math
//    │   │   │
//    │   │   ├── Chapter 1
//    │   │   │   │
//    │   │   │   └── Question 4
//    │   │   │
//    │   │   └── Chapter 2
//    │   │       │
//    │   │       └── Question 5
//    │   │
//    │   └── ...
//    │
//    ├── Class 6
//    │   │
//    │   ├── English
//    │   │   │
//    │   │   ├── Chapter 1
//    │   │   │
//    │   │   └── ...
//    │   │
//    │   ├── Math
//    │   │   │
//    │   │   ├── Chapter 1
//    │   │   │
//    │   │   └── ...
//    │   │
//    │   └── ...
//    │
//    └── ...





// this method would simply traverse the tree from the argument node, it would traverse towards the left side and find the smallest node in that subtree\
for examples, we have
                //          10
                //        /    \            
                //       /      \
                //     2         15
                //    / \        / \
                //   1   3      12  20
                //        \     / \
                //         4   11  13
                //          \
                //           6
                //          /
                //         5
// lets say we pass in the 15 node, the method would start traversal from 15 and keep moving towards the left of 15 until we find the smallest node, which would be 11
TreeNode* minValueNode(TreeNode* node) {
    TreeNode* current = node;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}



// for delete, we got 3 cases
// case 1: we wanna delete a leaf node, in this case, we can simply delete the node and then its parent node would point to null and thats it
// case 2: we wanna delete a parent node with one child, in this case, we would delete the parent node, but we would check which child it has, if the left child is null, then right child becomes new parent (takes the place of the deleted node simply), if right child is empty then left child takes the place of the parent node
// case 3: we have a parent node with 2 child, in this case we will perform inorder traversal to find the node that is right after the root in ascending order
// say we wanna delete 10, we would traverse our tree and find the node that is greater then 10, so 11, not any node greater then 10 btw, gotta be the next one exactly
// so we get 11, we swap the data part of the 10 node and 11 node so now 11 is the root, and then we delete the node that now has the data element of 10
TreeNode* deleteNode(TreeNode* root, int key) {
    if (root == nullptr) return root;

    // If the key to be deleted is smaller than the root's key, 
    // then it lies in the left subtree
    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    }
    // If the key to be deleted is greater than the root's key, 
    // then it lies in the right subtree
    else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    }
    // If the key is the same as the root's key, then this is the node to be deleted
    else {
        // Node with only one child or no child
        if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }

        // Node with two children: Get the inorder successor (smallest in the right subtree)
        TreeNode* temp = minValueNode(root->right);

        // Copy the inorder successor's content to this node
        root->data = temp->data;

        // Delete the inorder successor
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}


// simple traversal of the tree, just traverse using the same insert conditions, go left if smaller, go right if bigger, if you find the value then print that you found it, if not, return nothing
TreeNode* search(TreeNode* root, int key) {
    // If the root is null or the key is found at the root, return the root
    if (root == nullptr) {
        return root;
    }
    if (root->data == key) {
        cout << "Value found" << endl;
        return root;
    }

    // If the key is smaller than the root's key, search in the left subtree
    if (key < root->data) {
        return search(root->left, key);
    }
    // If the key is greater than the root's key, search in the right subtree
    return search(root->right, key);
}




int main() {
    // Create an empty binary tree
    TreeNode* root = nullptr;

// inserting values into the tree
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



// cout << root -> data << endl;
// deleteNode(root, 20);
// cout << root -> data << endl;
// deleteNode(root, 1);
// cout << root -> data << endl;
// deleteNode(root, 2);
// cout << root -> data << endl;
// deleteNode(root, 6);
// cout << root -> data << endl;
// deleteNode(root, 10);
// cout << root -> data << endl;
// deleteNode(root, 11);
// cout << root -> data << endl;
// deleteNode(root, 12);
// cout << root -> data << endl;


//              the tree would look like this after insertion
                //          10
                //        /    \            
                //       /      \
                //     2         15
                //    / \        / \
                //   1   3      12  20
                //        \     / \
                //         4   11  13
                //          \
                //           6
                //          /
                //         5



    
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















// educational institute ki class
#include <string>
#include "Class.h"      // we can create different header files for all of these classes and then store it and then call those header files in our main projecct to keep the code real clean and stuff ma dudes.
using namespace std;

class EducationInstitute {
private:
    string name;
    Class classes[100]; // Assuming a maximum of 100 classes

public:
    EducationInstitute(string instituteName) {name = instituteName;} 

    // Methods to add, remove, or get classes
    void addClass(Class newClass) {
        // Implement logic to add new class to the array
    }

    void removeClass(int classIndex) {
        // Implement logic to remove class from the array
    }

    Class& getClass(int classIndex) {
        // Implement logic to get class from the array
        return classes[classIndex];
    }
};


// class ki class
#include <string>
#include "Subject.h"

class Class {
private:
    std::string className;
    Subject subjects[100]; // Assuming a maximum of 100 subjects

public:
    Class(std::string name) : className(name) {}

    // Methods to add, remove, or get subjects
    void addSubject(Subject newSubject) {
        // Implement logic to add new subject to the array
    }

    void removeSubject(int subjectIndex) {
        // Implement logic to remove subject from the array
    }

    Subject& getSubject(int subjectIndex) {
        // Implement logic to get subject from the array
        return subjects[subjectIndex];
    }
};


// subjects ki class
#include <string>
#include "Chapter.h"

class Subject {
private:
    std::string subjectName;
    Chapter chapters[100]; // Assuming a maximum of 100 chapters

public:
    Subject(std::string name) : subjectName(name) {}

    // Methods to add, remove, or get chapters
    void addChapter(Chapter newChapter) {
        // Implement logic to add new chapter to the array
    }

    void removeChapter(int chapterIndex) {
        // Implement logic to remove chapter from the array
    }

    Chapter& getChapter(int chapterIndex) {
        // Implement logic to get chapter from the array
        return chapters[chapterIndex];
    }
};

// chapters ki class
#include <string>
#include "Question.h"

class Chapter {
private:
    std::string chapterName;
    Question questions[100]; // Assuming a maximum of 100 questions

public:
    Chapter(std::string name) : chapterName(name) {}

    // Methods to add, remove, or get questions
    void addQuestion(Question newQuestion) {
        // Implement logic to add new question to the array
    }

    void removeQuestion(int questionIndex) {
        // Implement logic to remove question from the array
    }

    Question& getQuestion(int questionIndex) {
        // Implement logic to get question from the array
        return questions[questionIndex];
    }
};



// questions ki class
#include <string>
class Question {
private:
    string questionText; // Text of the question
    string options[3];   // Array to store 3 options for the MCQ
    int correctOption;   // Index of the correct option (0, 1, or 2)

public:
    // Constructor to initialize question text and options
    Question(string qText, string opt1, string opt2, string opt3, int correctOpt) {
        questionText = qText;
        options[0] = opt1;
        options[1] = opt2;
        options[2] = opt3;
        correctOption = correctOpt;
    }

    // Method to display the question and options
    void displayQuestion() {
        cout << "Question: " << questionText << endl;
        for (int i = 0; i < 3; ++i) {
            cout << (i + 1) << ". " << options[i] << endl;
        }
    }

    // Method to check if a given option is correct
    bool isCorrect(int selectedOption) {
        return (selectedOption - 1) == correctOption;
    }
};


// main would look something like this
#include "EducationInstitute.h"
#include "Class.h"
#include "Subject.h"
#include "Chapter.h"
#include "Question.h"

int main() {
    // Your code here
    return 0;
}

