#include <iostream>

// Node structure for binary search tree
template <typename T>
struct Node {
    T data;
    Node<T>* left;
    Node<T>* right;

    Node(const T& value) : data(value), left(nullptr), right(nullptr) {}
};

// Binary search tree class
template <typename T>
class BinarySearchTree {
public:
    // Constructor
    BinarySearchTree() : root(nullptr) {}

    // Destructor
    ~BinarySearchTree() {
        destroyTree(root);
    }

    // Insert a value into the tree
    void insert(const T& value) {
        root = insertRecursive(root, value);
    }

    // Search for a value in the tree
    bool search(const T& value) const {
        return searchRecursive(root, value);
    }

    // Delete a value from the tree
    void remove(const T& value) {
        root = removeRecursive(root, value);
    }

    // Print the tree in-order
    void printInOrder() const {
        printInOrderRecursive(root);
    }

private:
    // Recursive function to insert a value into the tree
    Node<T>* insertRecursive(Node<T>* node, const T& value) {
        if (node == nullptr) {
            return new Node<T>(value);
        }

        if (value < node->data) {
            node->left = insertRecursive(node->left, value);
        } else if (value > node->data) {
            node->right = insertRecursive(node->right, value);
        }

        return node;
    }

    // Recursive function to search for a value in the tree
    bool searchRecursive(Node<T>* node, const T& value) const {
        if (node == nullptr) {
            return false;
        }

        if (value == node->data) {
            return true;
        }

        if (value < node->data) {
            return searchRecursive(node->left, value);
        } else {
            return searchRecursive(node->right, value);
        }
    }

    // Recursive function to delete a value from the tree
    Node<T>* removeRecursive(Node<T>* node, const T& value) {
        if (node == nullptr) {
            return node;
        }

        if (value < node->data) {
            node->left = removeRecursive(node->left, value);
        } else if (value > node->data) {
            node->right = removeRecursive(node->right, value);
        } else {
            // Node to be deleted found
            if (node->left == nullptr) {
                Node<T>* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                Node<T>* temp = node->left;
                delete node;
                return temp;
            }

            // Node has two children
            Node<T>* temp = findMin(node->right);
            node->data = temp->data;
            node->right = removeRecursive(node->right, temp->data);
        }

        return node;
    }

    // Function to find the minimum value node in a subtree
    Node<T>* findMin(Node<T>* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    // Function to destroy the tree
    void destroyTree(Node<T>* node) {
        if (node != nullptr) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

    // Function to print the tree in-order
    void printInOrderRecursive(Node<T>* node) const {
        if (node != nullptr) {
            printInOrderRecursive(node->left);
            std::cout << node->data << " ";
            printInOrderRecursive(node->right);
        }
    }

    Node<T>* root;
};

int main() {
    BinarySearchTree<int> bst;

    // Insert values into the tree
    bst.insert(50);
    bst.insert(30);
    bst.insert(20);
    bst.insert(40);
    bst.insert(70);
    bst.insert(60);
    bst.insert(80);

    // Print the tree in-order
    std::cout << "In-order traversal: ";
    bst.printInOrder();
    std::cout << std::endl;

    // Search for a value in the tree
    std::cout << "Searching for 40: " << (bst.search(40) ? "Found" : "Not found") << std::endl;

    // Delete a value from the tree
    bst.remove(20);

    // Print the tree in-order after deletion
    std::cout << "In-order traversal after deletion: ";
    bst.printInOrder();
    std::cout << std::endl;

    return 0;
}