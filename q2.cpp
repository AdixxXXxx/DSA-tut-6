#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};


void insertAtEnd(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (head == nullptr) {
        head = newNode;
        head->next = head; 
        return;
    }

    Node* temp = head;
    while (temp->next != head)
        temp = temp->next;

    temp->next = newNode;
    newNode->next = head; 
}


void displayCircular(Node* head) {
    if (head == nullptr) {
        cout << "List is empty.\n";
        return;
    }

    Node* temp = head;
    do {
        cout << temp->data << " ";
        temp = temp->next;
    } while (temp != head);

   
    cout << head->data << endl;
}

int main() {
    Node* head = nullptr;

    
    insertAtEnd(head, 20);
    insertAtEnd(head, 100);
    insertAtEnd(head, 40);
    insertAtEnd(head, 80);
    insertAtEnd(head, 60);

    cout << "Circular Linked List values (head repeated at end):\n";
    displayCircular(head);

    return 0;
}
