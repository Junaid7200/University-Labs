class Node:
    def __init__(self, data):
        self.data = data
        self.left = None
        self.right = None

class BinaryTree:
    def __init__(self):
        self.root = None

    def insert(self, root, val):
        if root is None:
            return Node(val)
        if val < root.data:
            root.left = self.insert(root.left, val)
        else:
            root.right = self.insert(root.right, val)
        return root

    def find_min(self, root):
        while root.left is not None:
            root = root.left
        return root

    def delete(self, root, val):
        if root is None:
            return root
        if val < root.data:
            root.left = self.delete(root.left, val)
        elif val > root.data:
            root.right = self.delete(root.right, val)
        else:
            if root.left is None:
                return root.right
            elif root.right is None:
                return root.left
            temp = self.find_min(root.right)
            root.data = temp.data
            root.right = self.delete(root.right, temp.data)
        return root

    def inorder(self, root):
        if root:
            self.inorder(root.left)
            print(root.data, end=" ")
            self.inorder(root.right)

    def preorder(self, root):
        if root:
            print(root.data, end=" ")
            self.preorder(root.left)
            self.preorder(root.right)

    def postorder(self, root):
        if root:
            self.postorder(root.left)
            self.postorder(root.right)
            print(root.data, end=" ")

# Usage
tree = BinaryTree()
root = None
root = tree.insert(root, 50)
tree.insert(root, 30)
tree.insert(root, 20)
tree.insert(root, 40)
tree.insert(root, 70)
tree.insert(root, 60)
tree.insert(root, 80)

print("In-order:", end=" ")
tree.inorder(root)
print()

print("Pre-order:", end=" ")
tree.preorder(root)
print()

print("Post-order:", end=" ")
tree.postorder(root)
print()

root = tree.delete(root, 50)

print("In-order after deletion:", end=" ")
tree.inorder(root)
print()
