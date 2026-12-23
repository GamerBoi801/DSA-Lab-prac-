#include <iostream>
#include <string>
using namespace std;

struct Node {
    string data;
    Node* next;
    Node(const string& val) : data(val), next(nullptr) {}
};

struct Queue {
    Node* front = nullptr;
    Node* rear = nullptr;

    bool isEmpty() { return front == nullptr; }

    void enqueue(const string& val) {
        Node* temp = new Node(val);
        if (!rear) {
            front = rear = temp;
            return;
        }
        rear->next = temp;
        rear = temp;
    }

    string dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return "";
        }
        Node* temp = front;
        string val = temp->data;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        return val;
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return;
        }
        for (Node* curr = front; curr; curr = curr->next)
            cout << curr->data << " ";
        cout << "\n";
    }
};

// Dequeue nodes one by one and print each string's length
void processLengths(Queue* q) {
    while (!q->isEmpty()) {
        string s = q->dequeue();
        cout << s << " -> length: " << s.length() << "\n";
    }
}

int main() {
    Queue q;
    q.enqueue("GIKI");
    q.enqueue("CS221L");
    q.enqueue("Final");

    cout << "Queue: ";
    q.display();

    processLengths(&q);
    return 0;
}