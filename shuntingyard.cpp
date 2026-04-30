#include <iostream>
#include <string>
#include <sstream>

using namespace std;

// The Node class: handles Tree pointers AND Linked List pointers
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

// Queue implementation using a Linked List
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

    bool isEmpty() {
        return front == nullptr;
    }
};

// Helper to determine operator precedence
int getPrecedence(string op) {
    if (op == "^") return 3;
    if (op == "*" || op == "/") return 2;
    if (op == "+" || op == "-") return 1;
    return 0;
}

void shuntingYard(string infix, Queue& output) {
    Stack ops;
    stringstream ss(infix);
    string token;

    while (ss >> token) {
        if (isdigit(token[0])) {
            output.enqueue(token); // Operands go to queue
        } else if (token == "(") {
            ops.push(new Node(token));
        } else if (token == ")") {
            while (!ops.isEmpty() && ops.peek()->data != "(") {
                output.enqueue(ops.pop()->data);
            }
            ops.pop(); // Remove the "("
        } else {
            // Operator logic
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
            // Operators take two operands from stack as children
            newNode->right = treeStack.pop(); // Right child first (Stack is LIFO)
            newNode->left = treeStack.pop();
        }
        treeStack.push(newNode);
    }
    return treeStack.pop();
}


void printPrefix(Node* root) {
    if (!root) return;
    cout << root->data << " ";
    printPrefix(root->left);
    printPrefix(root->right);
}

void printInfix(Node* root) {
    if (!root) return;
    if (root->left) cout << "( ";
    printInfix(root->left);
    cout << root->data << " ";
    printInfix(root->right);
    if (root->right) cout << ") ";
}

void printPostfix(Node* root) {
    if (!root) return;
    printPostfix(root->left);
    printPostfix(root->right);
    cout << root->data << " ";
}

int main() {
    string input;
    Queue postfixQueue;

    cout << "Enter expression (spaces between each token): ";
    getline(cin, input);

    // 1. Convert to Postfix
    shuntingYard(input, postfixQueue);
    
    // 2. Build Tree (Note: buildTree consumes the queue)
    Node* treeRoot = buildTree(postfixQueue);

    // 3. Recursive Outputs
    cout << "\nPrefix:  "; printPrefix(treeRoot);
    cout << "\nInfix:   "; printInfix(treeRoot);
    cout << "\nPostfix: "; printPostfix(treeRoot);
    cout << endl;

    return 0;
}
