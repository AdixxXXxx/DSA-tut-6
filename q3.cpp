#include <iostream>
using namespace std;

//  Doubly Linked List Node 
struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int val) : data(val), prev(nullptr), next(nullptr) {}
};

//  Circular Linked List Node 
struct CNode {
    int data;
    CNode* next;
    CNode(int val) : data(val), next(nullptr) {}
};

//  Functions for Doubly Linked List 
void insertDoublyEnd(DNode*& head, int val) {
    DNode* newNode = new DNode(val);
    if (head == nullptr) {
        head = newNode;
        return;
    }
    DNode* temp = head;
    while (temp->next != nullptr)
        temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}

int sizeOfDoublyList(DNode* head) {
    int count = 0;
    DNode* temp = head;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}

// Functions for Circular Linked List 
void insertCircularEnd(CNode*& head, int val) {
    CNode* newNode = new CNode(val);
    if (head == nullptr) {
        head = newNode;
        head->next = head; // make circular
        return;
    }
    CNode* temp = head;
    while (temp->next != head)
        temp = temp->next;
    temp->next = newNode;
    newNode->next = head;
}

int sizeOfCircularList(CNode* head) {
    if (head == nullptr) return 0;
    int count = 0;
    CNode* temp = head;
    do {
        count++;
        temp = temp->next;
    } while (temp != head);
    return count;
}

//  Main Function 
int main() {
    DNode* dHead = nullptr;
    CNode* cHead = nullptr;

    // Creating a Doubly Linked List: 10 <-> 20 <-> 30
    insertDoublyEnd(dHead, 10);
    insertDoublyEnd(dHead, 20);
    insertDoublyEnd(dHead, 30);

    // Creating a Circular Linked List: 5 -> 15 -> 25 -> (back to head)
    insertCircularEnd(cHead, 5);
    insertCircularEnd(cHead, 15);
    insertCircularEnd(cHead, 25);

    cout << "Size of Doubly Linked List: " << sizeOfDoublyList(dHead) << endl;
    cout << "Size of Circular Linked List: " << sizeOfCircularList(cHead) << endl;

    return 0;
}
