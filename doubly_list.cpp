#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;

    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

// ============================================================
// CORE DLL OPERATIONS
// ============================================================

// 1. Insert at the front (head)
void insertFront(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (!head) {
        head = newNode;
        return;
    }
    newNode->next = head;
    head->prev = newNode;
    head = newNode;
}

// 2. Insert at the end (tail)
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

// 3. Insert after a specific value
void insertAfter(Node* head, int target, int val) {
    Node* curr = head;
    while (curr && curr->data != target) curr = curr->next;
    if (!curr) return; // target not found

    Node* newNode = new Node(val);
    newNode->next = curr->next;
    newNode->prev = curr;
    if (curr->next) curr->next->prev = newNode;
    curr->next = newNode;
}

// 4. Delete first node matching a value (handles head, middle, tail, not found)
void deleteByValue(Node*& head, int val) {
    Node* curr = head;
    while (curr && curr->data != val) curr = curr->next;
    if (!curr) return; // not found

    if (curr == head) head = curr->next;
    if (curr->next) curr->next->prev = curr->prev;
    if (curr->prev) curr->prev->next = curr->next;
    delete curr;
}

// 5. Display forward
void displayForward(Node* head) {
    for (Node* curr = head; curr; curr = curr->next)
        cout << curr->data << " ";
    cout << "\n";
}

// 6. Display backward
void displayBackward(Node* head) {
    if (!head) return;
    Node* curr = head;
    while (curr->next) curr = curr->next;
    for (; curr; curr = curr->prev)
        cout << curr->data << " ";
    cout << "\n";
}

// 7. Count nodes
int countNodes(Node* head) {
    int count = 0;
    for (Node* curr = head; curr; curr = curr->next) count++;
    return count;
}

// ============================================================
// ADDENDUM: COMMON DLL PROBLEMS
// ============================================================

// A1. Check if DLL is a Palindrome (two pointers inward)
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

// A2. Find the Middle (Half) node using slow/fast pointers
Node* findMiddle(Node* head) {
    if (!head) return nullptr;
    Node* slow = head;
    Node* fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow; // for even length, returns the first middle node
}

// A3. Split DLL into two halves (returns head of the second half)
Node* splitInHalf(Node* head) {
    if (!head || !head->next) return nullptr;
    Node* mid = findMiddle(head);
    Node* secondHalf = mid->next;
    mid->next = nullptr;
    if (secondHalf) secondHalf->prev = nullptr;
    return secondHalf;
}

// A4. Remove duplicates from an UNSORTED DLL
void removeDuplicatesUnsorted(Node* head) {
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

// A5. Remove duplicates from a SORTED DLL (O(n) time)
void removeDuplicatesSorted(Node* head) {
    Node* curr = head;
    while (curr && curr->next) {
        if (curr->data == curr->next->data) {
            Node* dup = curr->next;
            curr->next = dup->next;
            if (dup->next) dup->next->prev = curr;
            delete dup;
        } else {
            curr = curr->next;
        }
    }
}

// A6. Reverse a DLL in-place (swap prev and next for every node)
void reverseDLL(Node*& head) {
    if (!head || !head->next) return;
    Node* curr = head;
    Node* temp = nullptr;

    while (curr) {
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        curr = curr->prev; // move to original next
    }
    if (temp) head = temp->prev;
}

// A7. Find pairs with a given sum in a SORTED DLL (two pointers)
void findPairsWithSum(Node* head, int target) {
    if (!head) return;
    Node* left = head;
    Node* right = head;
    while (right->next) right = right->next;

    bool found = false;
    while (left != right && right->next != left) {
        int sum = left->data + right->data;
        if (sum == target) {
            cout << "(" << left->data << ", " << right->data << ") ";
            found = true;
            left = left->next;
            right = right->prev;
        } else if (sum < target) {
            left = left->next;
        } else {
            right = right->prev;
        }
    }
    if (!found) cout << "None";
    cout << "\n";
}

// ============================================================
// MAIN (Quick Tests)
// ============================================================
int main() {
    Node* head = nullptr;
    int vals[] = {1, 2, 3, 2, 1};
    for (int v : vals) insertEnd(head, v);

    cout << "List: ";
    displayForward(head);
    cout << "Is Palindrome: " << (isPalindrome(head) ? "Yes" : "No") << "\n";

    Node* mid = findMiddle(head);
    cout << "Middle node: " << (mid ? mid->data : -1) << "\n";

    reverseDLL(head);
    cout << "Reversed: ";
    displayForward(head);

    insertEnd(head, 3);
    insertEnd(head, 4);
    removeDuplicatesUnsorted(head);
    cout << "After removing duplicates: ";
    displayForward(head);

    deleteByValue(head, 2);
    cout << "After deleting 2: ";
    displayForward(head);

    Node* second = splitInHalf(head);
    cout << "First half: ";
    displayForward(head);
    cout << "Second half: ";
    displayForward(second);

    return 0;
}
