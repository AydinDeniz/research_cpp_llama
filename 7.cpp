#include <iostream>

struct Node {
    int data;
    Node* next;
};

void reverseLinkedList(Node** head) {
    Node* prev = nullptr;
    Node* current = *head;
    Node* next = nullptr;

    while (current != nullptr) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    *head = prev;
}

void printLinkedList(Node* head) {
    while (head != nullptr) {
        std::cout << head->data << " ";
        head = head->next;
    }
    std::cout << std::endl;
}

int main() {
    Node* head = new Node{1};
    head->next = new Node{2};
    head->next->next = new Node{3};
    head->next->next->next = new Node{4};

    std::cout << "Original Linked List: ";
    printLinkedList(head);

    reverseLinkedList(&head);

    std::cout << "Reversed Linked List: ";
    printLinkedList(head);

    return 0;
}