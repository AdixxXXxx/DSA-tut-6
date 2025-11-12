#include <iostream>
using namespace std;

struct Node {
    char data;
    Node* prev;
    Node* next;
    Node(char val) : data(val), prev(nullptr), next(nullptr) {}
};


void insertAtEnd(Node*& head, char val) {
    Node* newNode = new Node(val);
    if (head == nullptr) {
        head = newNode;
        return;
    }

    Node* temp = head;
    while (temp->next != nullptr)
        temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
}


void display(Node* head) {
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data;
        if (temp->next) cout << " <-> ";
        temp = temp->next;
    }
    cout << "\n";
}

bool isPalindrome(Node* head) {
    if (head == nullptr || head->next == nullptr)
        return true;

    Node* left = head;
    Node* right = head;

    
    while (right->next != nullptr)
        right = right->next;

    
    while (left != right && right->next != left) {
        if (left->data != right->data)
            return false;
        left = left->next;
        right = right->prev;
    }

    return true;
}

int main() {
    Node* head = nullptr;

    
    string input;
    cout << "Enter characters (without space): ";
    cin >> input;

    for (char ch : input)
        insertAtEnd(head, ch);

    cout << "Doubly Linked List: ";
    display(head);

    if (isPalindrome(head))
        cout << "The linked list is a palindrome.\n";
    else
        cout << "The linked list is not a palindrome.\n";

    return 0;
}
