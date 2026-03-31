#include <iostream>

struct Node {
    int data;
    Node* next;
};

Node* mergeLinkedLists(Node* head1, Node* head2) {
    if (head1 == nullptr) {
        return head2;
    }
    if (head2 == nullptr) {
        return head1;
    }

    if (head1->data <= head2->data) {
        head1->next = mergeLinkedLists(head1->next, head2);
        return head1;
    } else {
        head2->next = mergeLinkedLists(head1, head2->next);
        return head2;
    }
}

void printLinkedList(Node* head) {
    while (head != nullptr) {
        std::cout << head->data << " ";
        head = head->next;
    }
    std::cout << std::endl;
}

int main() {
    Node* head1 = new Node{1};
    head1->next = new Node{3};
    head1->next->next = new Node{5};

    Node* head2 = new Node{2};
    head2->next = new Node{4};
    head2->next->next = new Node{6};

    std::cout << "Linked List 1: ";
    printLinkedList(head1);

    std::cout << "Linked List 2: ";
    printLinkedList(head2);

    Node* mergedHead = mergeLinkedLists(head1, head2);

    std::cout << "Merged Linked List: ";
    printLinkedList(mergedHead);

    return 0;
}