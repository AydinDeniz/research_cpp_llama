#include <iostream>
#include <fstream>
#include <queue>
#include <stdexcept>

// Structure to represent a binary tree node
struct Node {
    int value;
    Node* left;
    Node* right;

    Node(int value) : value(value), left(nullptr), right(nullptr) {}
};

// Function to serialize a binary tree to a file
void serialize(const Node* root, const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file for writing");
    }

    std::queue<const Node*> queue;
    queue.push(root);

    while (!queue.empty()) {
        const Node* node = queue.front();
        queue.pop();

        if (node == nullptr) {
            // Write a sentinel value to indicate a null node
            int sentinel = -1;
            file.write(reinterpret_cast<char*>(&sentinel), sizeof(int));
        } else {
            // Write the node's value
            file.write(reinterpret_cast<const char*>(&node->value), sizeof(int));

            // Enqueue the node's children
            queue.push(node->left);
            queue.push(node->right);
        }
    }

    file.close();
}

// Function to reconstruct a binary tree from a file
Node* deserialize(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file for reading");
    }

    int value;
    file.read(reinterpret_cast<char*>(&value), sizeof(int));
    if (value == -1) {
        // If the first value is the sentinel, the tree is empty
        return nullptr;
    }

    Node* root = new Node(value);
    std::queue<Node*> queue;
    queue.push(root);

    while (!queue.empty()) {
        Node* node = queue.front();
        queue.pop();

        // Read the values of the node's children
        file.read(reinterpret_cast<char*>(&value), sizeof(int));
        if (value != -1) {
            node->left = new Node(value);
            queue.push(node->left);
        }

        file.read(reinterpret_cast<char*>(&value), sizeof(int));
        if (value != -1) {
            node->right = new Node(value);
            queue.push(node->right);
        }
    }

    file.close();
    return root;
}

int main() {
    try {
        // Create a sample binary tree
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->left->right = new Node(5);

        // Serialize the tree to a file
        serialize(root, "tree.bin");

        // Deserialize the tree from the file
        Node* deserializedRoot = deserialize("tree.bin");

        // Print the deserialized tree
        std::queue<Node*> queue;
        queue.push(deserializedRoot);
        while (!queue.empty()) {
            Node* node = queue.front();
            queue.pop();
            if (node != nullptr) {
                std::cout << node->value << " ";
                queue.push(node->left);
                queue.push(node->right);
            }
        }
        std::cout << std::endl;

        // Clean up
        delete deserializedRoot->left->left;
        delete deserializedRoot->left->right;
        delete deserializedRoot->left;
        delete deserializedRoot->right;
        delete deserializedRoot;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}