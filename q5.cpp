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
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr && temp->next != head)
        temp = temp->next;
    temp->next = newNode;
}


void makeCircular(Node*& head) {
    if (head == nullptr) return;
    Node* temp = head;
    while (temp->next != nullptr)
        temp = temp->next;
    temp->next = head;  
}

r
bool isCircular(Node* head) {
    if (head == nullptr) return false;

    Node* temp = head->next;
    while (temp != nullptr && temp != head)
        temp = temp->next;

    return (temp == head);
}


void display(Node* head) {
    if (head == nullptr) {
        cout << "List is empty.\n";
        return;
    }
    Node* temp = head;
    int count = 0;
    cout << "Linked List: ";
    while (temp != nullptr && count < 20) {  
        cout << temp->data << " ";
        temp = temp->next;
        count++;
    }
    cout << "\n";
}

int main() {
    Node* head = nullptr;

    
    insertAtEnd(head, 10);
    insertAtEnd(head, 20);
    insertAtEnd(head, 30);

    cout << "Initially:\n";
    display(head);

    if (isCircular(head))
        cout << "The linked list is circular.\n";
    else
        cout << "The linked list is NOT circular.\n";

    
    makeCircular(head);

    cout << "\nAfter making circular:\n";
    if (isCircular(head))
        cout << "The linked list is circular.\n";
    else
        cout << "The linked list is NOT circular.\n";

    return 0;
}
