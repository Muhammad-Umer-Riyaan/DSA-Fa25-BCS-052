#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

// Node of AVL Tree
class Node {
public:
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int value) {
        data = value;
        left = right = NULL;
        height = 1;
    }
};

class AVLTree {
private:
    Node* root;

    int getHeight(Node* node) {
        if (node == NULL)
            return 0;
        return node->height;
    }

    int getBalance(Node* node) {
        if (node == NULL)
            return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    // Right rotation (LL case)
    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));

        return x;
    }

    // Left rotation (RR case)
    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));

        return y;
    }

    Node* insertNode(Node* node, int value) {
        // Normal BST insertion
        if (node == NULL)
            return new Node(value);

        if (value < node->data)
            node->left = insertNode(node->left, value);
        else if (value > node->data)
            node->right = insertNode(node->right, value);
        else
            return node; // Duplicate values are not inserted

        // Update height
        node->height = 1 + max(getHeight(node->left),
                               getHeight(node->right));

        // Check balance factor
        int balance = getBalance(node);

        // LL Case: Left Left
        if (balance > 1 && value < node->left->data)
            return rightRotate(node);

        // RR Case: Right Right
        if (balance < -1 && value > node->right->data)
            return leftRotate(node);

        // LR Case: Left Right
        if (balance > 1 && value > node->left->data) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // RL Case: Right Left
        if (balance < -1 && value < node->right->data) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

public:
    AVLTree() {
        root = NULL;
    }

    void insert(int value) {
        root = insertNode(root, value);
        cout << value << " inserted (if it was not a duplicate).\n";
    }

    // Level order traversal (Breadth First Search)
    void levelOrder() {
        if (root == NULL) {
            cout << "Tree is empty.\n";
            return;
        }

        queue<Node*> q;
        q.push(root);

        cout << "Level Order Traversal: ";

        while (!q.empty()) {
            Node* current = q.front();
            q.pop();

            cout << current->data << " ";

            if (current->left != NULL)
                q.push(current->left);

            if (current->right != NULL)
                q.push(current->right);
        }

        cout << endl;
    }
};

int main() {
    AVLTree tree;
    int choice, value;

    do {
        cout << "\n===== AVL TREE MENU =====\n";
        cout << "1. Insert a node\n";
        cout << "2. Level Order Traversal\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value to insert: ";
            cin >> value;
            tree.insert(value);
            break;

        case 2:
            tree.levelOrder();
            break;

        case 3:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 3);

    return 0;
}
