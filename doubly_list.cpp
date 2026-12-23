#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

// 1. Insert at the end
void insertEnd(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (!head) {
        head = newNode;
        return;
    }
    Node* curr = head;
    while (curr->next) curr = curr->next;
    curr->next = newNode;
    newNode->prev = curr;
}

// 2. Display list
void display(Node* head) {
    for (Node* curr = head; curr; curr = curr->next)
        cout << curr->data << " ";
    cout << "\n";
}

// 3. Delete first node matching value (handles head, middle, tail, not found)
void deleteByValue(Node*& head, int val) {
    Node* curr = head;
    while (curr && curr->data != val) curr = curr->next;
    if (!curr) return; // value not found

    if (curr == head) head = curr->next;
    if (curr->next) curr->next->prev = curr->prev;
    if (curr->prev) curr->prev->next = curr->next;
    delete curr;
}

// 4. Palindrome check (two pointers moving inward)
bool isPalindrome(Node* head) {
    if (!head) return true;
    Node* left = head;
    Node* right = head;
    while (right->next) right = right->next;

    while (left != right && right->next != left) {
        if (left->data != right->data) return false;
        left = left->next;
        right = right->prev;
    }
    return true;
}

// 5. Remove duplicates from unsorted DLL
void removeDuplicates(Node* head) {
    for (Node* curr = head; curr; curr = curr->next) {
        Node* runner = curr->next;
        while (runner) {
            Node* nextNode = runner->next;
            if (runner->data == curr->data) {
                if (runner->next) runner->next->prev = runner->prev;
                if (runner->prev) runner->prev->next = runner->next;
                delete runner;
            }
            runner = nextNode;
        }
    }
}

int main() {
    Node* head = nullptr;
    int vals[] = {1, 2, 3, 3, 4, 4};
    for (int v : vals) insertEnd(head, v);

    cout << "Original: ";
    display(head);

    removeDuplicates(head);
    cout << "No duplicates: ";
    display(head);

    deleteByValue(head, 2);
    cout << "After deleting 2: ";
    display(head);

    cout << "Is palindrome: " << (isPalindrome(head) ? "Yes" : "No") << "\n";
    return 0;
}