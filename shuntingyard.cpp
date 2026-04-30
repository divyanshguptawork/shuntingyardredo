#include <iostream>
#include <string>

using namespace std;

// the node class: handles tree pointers and linked list pointers
struct Node {
    string data;
    Node *left, *right; // For the Tree
    Node *next;         // For the Stack/Queue

    Node(string val) : data(val), left(nullptr), right(nullptr), next(nullptr) {}
};

// Stack implementation using a Linked List
struct Stack {
    Node* top = nullptr;

    void push(Node* n) {
        if (!n) return;
        n->next = top;
        top = n;
    }

    Node* pop() {
        if (!top) return nullptr;
        Node* temp = top;
        top = top->next;
        return temp;
    }

    Node* peek() {
        return top;
    }

    bool isEmpty() {
        return top == nullptr;
    }
};

int main() {
    cout << "Step 1: Stack and Node initialized." << endl;
    return 0;
}
