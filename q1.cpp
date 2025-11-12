#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

// ----------------- DOUBLY LINKED LIST -----------------
class DoublyLinkedList {
private:
    Node* head;

public:
    DoublyLinkedList() : head(nullptr) {}

    // Insert at beginning, end, before/after
    void insert(int val, int pos, int refVal = -1) {
        Node* newNode = new Node(val);

        // case 1: insert as first node
        if (pos == 1) {
            newNode->next = head;
            if (head != nullptr)
                head->prev = newNode;
            head = newNode;
            cout << val << " inserted at beginning.\n";
            return;
        }

        // case 2: insert at end
        if (pos == 2) {
            if (head == nullptr) {
                head = newNode;
                cout << val << " inserted as first node.\n";
                return;
            }
            Node* temp = head;
            while (temp->next != nullptr)
                temp = temp->next;
            temp->next = newNode;
            newNode->prev = temp;
            cout << val << " inserted at end.\n";
            return;
        }

        // case 3: insert before/after a specific node
        Node* temp = head;
        while (temp != nullptr && temp->data != refVal)
            temp = temp->next;

        if (temp == nullptr) {
            cout << "Reference value " << refVal << " not found.\n";
            delete newNode;
            return;
        }

        if (pos == 3) { // insert before refVal
            newNode->next = temp;
            newNode->prev = temp->prev;
            if (temp->prev)
                temp->prev->next = newNode;
            else
                head = newNode;
            temp->prev = newNode;
            cout << val << " inserted before " << refVal << ".\n";
        } else if (pos == 4) { // insert after refVal
            newNode->next = temp->next;
            newNode->prev = temp;
            if (temp->next)
                temp->next->prev = newNode;
            temp->next = newNode;
            cout << val << " inserted after " << refVal << ".\n";
        }
    }

    // Delete a specific node
    void deleteNode(int val) {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        Node* temp = head;
        while (temp != nullptr && temp->data != val)
            temp = temp->next;

        if (temp == nullptr) {
            cout << "Node " << val << " not found.\n";
            return;
        }

        if (temp->prev)
            temp->prev->next = temp->next;
        else
            head = temp->next;

        if (temp->next)
            temp->next->prev = temp->prev;

        delete temp;
        cout << "Node " << val << " deleted.\n";
    }

    // Search for a node
    void search(int val) {
        Node* temp = head;
        int pos = 1;
        while (temp != nullptr) {
            if (temp->data == val) {
                cout << "Node " << val << " found at position " << pos << ".\n";
                return;
            }
            temp = temp->next;
            pos++;
        }
        cout << "Node " << val << " not found.\n";
    }

    // Display list
    void display() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }
        Node* temp = head;
        cout << "Doubly Linked List: ";
        while (temp) {
            cout << temp->data;
            if (temp->next) cout << " <-> ";
            temp = temp->next;
        }
        cout << "\n";
    }
};

// ----------------- CIRCULAR LINKED LIST -----------------
class CircularLinkedList {
private:
    Node* head;

public:
    CircularLinkedList() : head(nullptr) {}

    // Insert at beginning, end, before/after
    void insert(int val, int pos, int refVal = -1) {
        Node* newNode = new Node(val);

        // case 1: insert as first node
        if (pos == 1) {
            if (head == nullptr) {
                head = newNode;
                newNode->next = head;
            } else {
                Node* temp = head;
                while (temp->next != head)
                    temp = temp->next;
                newNode->next = head;
                temp->next = newNode;
                head = newNode;
            }
            cout << val << " inserted at beginning.\n";
            return;
        }

        // case 2: insert at end
        if (pos == 2) {
            if (head == nullptr) {
                head = newNode;
                newNode->next = head;
            } else {
                Node* temp = head;
                while (temp->next != head)
                    temp = temp->next;
                temp->next = newNode;
                newNode->next = head;
            }
            cout << val << " inserted at end.\n";
            return;
        }

        // case 3 & 4: before or after a specific node
        Node* temp = head;
        do {
            if (temp->data == refVal)
                break;
            temp = temp->next;
        } while (temp != head);

        if (temp->data != refVal) {
            cout << "Reference value " << refVal << " not found.\n";
            delete newNode;
            return;
        }

        if (pos == 3) { // before
            Node* prev = head;
            while (prev->next != temp)
                prev = prev->next;
            newNode->next = temp;
            prev->next = newNode;
            if (temp == head)
                head = newNode;
            cout << val << " inserted before " << refVal << ".\n";
        } else if (pos == 4) { // after
            newNode->next = temp->next;
            temp->next = newNode;
            cout << val << " inserted after " << refVal << ".\n";
        }
    }

    // Delete specific node
    void deleteNode(int val) {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        Node* curr = head;
        Node* prev = nullptr;

        // find node
        do {
            if (curr->data == val)
                break;
            prev = curr;
            curr = curr->next;
        } while (curr != head);

        if (curr->data != val) {
            cout << "Node " << val << " not found.\n";
            return;
        }

        if (curr == head && curr->next == head) {
            delete curr;
            head = nullptr;
        } else if (curr == head) {
            Node* temp = head;
            while (temp->next != head)
                temp = temp->next;
            head = head->next;
            temp->next = head;
            delete curr;
        } else {
            prev->next = curr->next;
            delete curr;
        }
        cout << "Node " << val << " deleted.\n";
    }

    // Search for a node
    void search(int val) {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        Node* temp = head;
        int pos = 1;
        do {
            if (temp->data == val) {
                cout << "Node " << val << " found at position " << pos << ".\n";
                return;
            }
            temp = temp->next;
            pos++;
        } while (temp != head);

        cout << "Node " << val << " not found.\n";
    }

    // Display circular list
    void display() {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        Node* temp = head;
        cout << "Circular Linked List: ";
        do {
            cout << temp->data;
            if (temp->next != head) cout << " -> ";
            temp = temp->next;
        } while (temp != head);
        cout << " -> (back to head)\n";
    }
};

// ----------------- MAIN MENU -----------------
int main() {
    DoublyLinkedList dll;
    CircularLinkedList cll;
    int choice, val, ref;

    do {
        cout << "\n------ Linked List Menu ------\n";
        cout << "1. Insert in Doubly Linked List\n";
        cout << "2. Delete from Doubly Linked List\n";
        cout << "3. Search in Doubly Linked List\n";
        cout << "4. Display Doubly Linked List\n";
        cout << "5. Insert in Circular Linked List\n";
        cout << "6. Delete from Circular Linked List\n";
        cout << "7. Search in Circular Linked List\n";
        cout << "8. Display Circular Linked List\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                cout << "1.Beginning  2.End  3.Before  4.After\nEnter option: ";
                cin >> ref;
                if (ref == 3 || ref == 4) {
                    int refVal;
                    cout << "Enter reference value: ";
                    cin >> refVal;
                    dll.insert(val, ref, refVal);
                } else {
                    dll.insert(val, ref);
                }
                break;

            case 2:
                cout << "Enter value to delete: ";
                cin >> val;
                dll.deleteNode(val);
                break;

            case 3:
                cout << "Enter value to search: ";
                cin >> val;
                dll.search(val);
                break;

            case 4:
                dll.display();
                break;

            case 5:
                cout << "Enter value: ";
                cin >> val;
                cout << "1.Beginning  2.End  3.Before  4.After\nEnter option: ";
                cin >> ref;
                if (ref == 3 || ref == 4) {
                    int refVal;
                    cout << "Enter reference value: ";
                    cin >> refVal;
                    cll.insert(val, ref, refVal);
                } else {
                    cll.insert(val, ref);
                }
                break;

            case 6:
                cout << "Enter value to delete: ";
                cin >> val;
                cll.deleteNode(val);
                break;

            case 7:
                cout << "Enter value to search: ";
                cin >> val;
                cll.search(val);
                break;

            case 8:
                cll.display();
                break;

            case 0:
                cout << "Exiting program.\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
