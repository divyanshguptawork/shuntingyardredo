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

struct Queue {
    Node *front = nullptr, *rear = nullptr;

    void enqueue(string val) {
        Node* newNode = new Node(val);
        if (!rear) {
            front = rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }

    string dequeue() {
        if (!front) return "";
        Node* temp = front;
        string val = temp->data;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        return val;
    }

    bool isEmpty() { return front == nullptr; }
};

int getPrecedence(string op) {
    if (op == "^") return 3;
    if (op == "*" || op == "/") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
}

void shuntingYard(string expression, Queue& output) {
    Stack ops;
    stringstream ss(expression);
    string token;

    while (ss >> token) {
        if (isdigit(token[0])) {
            output.enqueue(token);
        } else if (token == "(") {
            ops.push(new Node(token));
        } else if (token == ")") {
            while (!ops.isEmpty() && ops.peek()->data != "(") {
                output.enqueue(ops.pop()->data);
            }
            ops.pop(); // Remove the "("
        } else {
            while (!ops.isEmpty() && getPrecedence(ops.peek()->data) >= getPrecedence(token)) {
                output.enqueue(ops.pop()->data);
            }
            ops.push(new Node(token));
        }
    }
    while (!ops.isEmpty()) {
        output.enqueue(ops.pop()->data);
    }
}

Node* buildTree(Queue& postfix) {
    Stack treeStack;
    while (!postfix.isEmpty()) {
        string val = postfix.dequeue();
        Node* newNode = new Node(val);

        if (!isdigit(val[0])) { // It's an operator
            newNode->right = treeStack.pop(); // Right child first
            newNode->left = treeStack.pop();
        }
        treeStack.push(newNode);
    }
    return treeStack.pop();
}


int main() {
    cout << "Step 1: Stack and Node initialized." << endl;
    return 0;
}
