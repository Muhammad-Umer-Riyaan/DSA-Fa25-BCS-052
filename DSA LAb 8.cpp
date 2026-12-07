#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = NULL;
        right = NULL;
    }
};

class BST {
private:
    Node* root;

    Node* insertNode(Node* node, int value) {
        if (node == NULL)
            return new Node(value);

        if (value < node->data)
            node->left = insertNode(node->left, value);
        else if (value > node->data)
            node->right = insertNode(node->right, value);

        return node;
    }

    // Preorder with Right Branch Priority: NRL
    void preOrderNRL(Node* node) {
        if (node == NULL)
            return;

        cout << node->data << " ";       // Node
        preOrderNRL(node->right);        // Right
        preOrderNRL(node->left);         // Left
    }

    // Postorder with Right Branch Priority: RLN
    void postOrderRLN(Node* node) {
        if (node == NULL)
            return;

        postOrderRLN(node->right);       // Right
        postOrderRLN(node->left);        // Left
        cout << node->data << " ";       // Node
    }

    // Inorder with Right Branch Priority: RNL
    void inOrderRNL(Node* node) {
        if (node == NULL)
            return;

        inOrderRNL(node->right);         // Right
        cout << node->data << " ";       // Node
        inOrderRNL(node->left);          // Left
    }

    // Print all leaf nodes
    void printLeafNodes(Node* node) {
        if (node == NULL)
            return;

        if (node->left == NULL && node->right == NULL) {
            cout << node->data << " ";
            return;
        }

        printLeafNodes(node->left);
        printLeafNodes(node->right);
    }

    // Count leaf nodes
    int countLeafNodes(Node* node) {
        if (node == NULL)
            return 0;

        if (node->left == NULL && node->right == NULL)
            return 1;

        return countLeafNodes(node->left) +
               countLeafNodes(node->right);
    }

    // Find the smallest node in a subtree
    Node* findMin(Node* node) {
        while (node != NULL && node->left != NULL)
            node = node->left;

        return node;
    }

    // Delete a node from BST
    Node* deleteNode(Node* node, int value) {
        if (node == NULL)
            return NULL;

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        }
        else {
            // Case 1: Node has no child (leaf node)
            if (node->left == NULL && node->right == NULL) {
                delete node;
                return NULL;
            }

            // Case 2: Node has only right child
            else if (node->left == NULL) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            // Case 2: Node has only left child
            else if (node->right == NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Case 3: Node has both children
            // Replace with inorder successor (smallest in right subtree)
            Node* successor = findMin(node->right);
            node->data = successor->data;
            node->right = deleteNode(node->right, successor->data);
        }

        return node;
    }

    void displayInorder(Node* node) {
        if (node == NULL)
            return;

        displayInorder(node->left);
        cout << node->data << " ";
        displayInorder(node->right);
    }

public:
    BST() {
        root = NULL;
    }

    void insert(int value) {
        root = insertNode(root, value);
        cout << "Insertion completed (duplicate values are ignored).\n";
    }

    void preOrder() {
        if (root == NULL) {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "Preorder (NRL): ";
        preOrderNRL(root);
        cout << endl;
    }

    void postOrder() {
        if (root == NULL) {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "Postorder (RLN): ";
        postOrderRLN(root);
        cout << endl;
    }

    void inOrder() {
        if (root == NULL) {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "Inorder (RNL): ";
        inOrderRNL(root);
        cout << endl;
    }

    void showLeafNodes() {
        if (root == NULL) {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "Leaf nodes: ";
        printLeafNodes(root);
        cout << endl;
    }

    void showLeafCount() {
        cout << "Total leaf nodes: " << countLeafNodes(root) << endl;
    }

    void remove(int value) {
        if (root == NULL) {
            cout << "Tree is empty. Nothing to delete.\n";
            return;
        }

        // Check whether the value exists before deletion
        Node* current = root;
        while (current != NULL && current->data != value) {
            if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        if (current == NULL) {
            cout << value << " not found in the BST.\n";
            return;
        }

        root = deleteNode(root, value);
        cout << value << " deleted successfully.\n";
    }

    void displayBST() {
        if (root == NULL) {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "BST (normal inorder, ascending): ";
        displayInorder(root);
        cout << endl;
    }
};

int main() {
    BST tree;
    int choice, value;

    do {
        cout << "\n========== DSA LAB 7: BST ==========\n";
        cout << "1. Insert a node\n";
        cout << "2. Preorder Traversal (NRL)\n";
        cout << "3. Postorder Traversal (RLN)\n";
        cout << "4. Inorder Traversal (RNL)\n";
        cout << "5. Print Leaf Nodes\n";
        cout << "6. Count Leaf Nodes\n";
        cout << "7. Delete a Node\n";
        cout << "8. Display BST (ascending order)\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value to insert: ";
            cin >> value;
            tree.insert(value);
            break;

        case 2:
            tree.preOrder();
            break;

        case 3:
            tree.postOrder();
            break;

        case 4:
            tree.inOrder();
            break;

        case 5:
            tree.showLeafNodes();
            break;

        case 6:
            tree.showLeafCount();
            break;

        case 7:
            cout << "Enter value to delete: ";
            cin >> value;
            tree.remove(value);
            break;

        case 8:
            tree.displayBST();
            break;

        case 9:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 9);

    return 0;
}
