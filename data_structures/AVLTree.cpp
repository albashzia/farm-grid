
#include <iostream>
#include <string>
using namespace std;

class AVLTree {

private:

    struct Node {
        int id;
        string name;
        int fieldID = 0;
        string planted;
        string harvest;

        int height;

        Node* left;
        Node* right;
    };

    Node* root;

    int maximum(int a, int b) {

        if (a > b) {
            return a;
        }

        return b;
    }

    int getHeight(Node* node) {

        if (node == nullptr) {
            return 0;
        }

        return node->height;
    }

    int getBalance(Node* node) {

        if (node == nullptr) {
            return 0;
        }

        return getHeight(node->left) - getHeight(node->right);
    }

    Node* createNode(int id, string name) {

        Node* newNode = new Node;

        newNode->id = id;
        newNode->name = name;
        newNode->height = 1;

        newNode->left = nullptr;
        newNode->right = nullptr;

        return newNode;
    }

    Node* rightRotate(Node* y) {

        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        y->height = 1 + maximum(
            getHeight(y->left),
            getHeight(y->right)
        );

        x->height = 1 + maximum(
            getHeight(x->left),
            getHeight(x->right)
        );

        return x;
    }

    Node* leftRotate(Node* x) {

        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        x->height = 1 + maximum(
            getHeight(x->left),
            getHeight(x->right)
        );

        y->height = 1 + maximum(
            getHeight(y->left),
            getHeight(y->right)
        );

        return y;
    }

    Node* insertNode(Node* node, int id, string name) {

        if (node == nullptr) {
            return createNode(id, name);
        }

        if (id < node->id) {
            node->left = insertNode(node->left, id, name);
        }
        else if (id > node->id) {
            node->right = insertNode(node->right, id, name);
        }
        else {
            cout << "Duplicate record ID.\n";
            return node;
        }

        node->height = 1 + maximum(
            getHeight(node->left),
            getHeight(node->right)
        );

        int balance = getBalance(node);

        // Left Left Case
        if (balance > 1 && id < node->left->id) {
            return rightRotate(node);
        }

        // Right Right Case
        if (balance < -1 && id > node->right->id) {
            return leftRotate(node);
        }

        // Left Right Case
        if (balance > 1 && id > node->left->id) {

            node->left = leftRotate(node->left);

            return rightRotate(node);
        }

        // Right Left Case
        if (balance < -1 && id < node->right->id) {

            node->right = rightRotate(node->right);

            return leftRotate(node);
        }

        return node;
    }

    Node* findMin(Node* node) {

        while (node->left != nullptr) {
            node = node->left;
        }

        return node;
    }

    Node* deleteNode(Node* node, int id) {

        if (node == nullptr) {
            return nullptr;
        }

        if (id < node->id) {
            node->left = deleteNode(node->left, id);
        }
        else if (id > node->id) {
            node->right = deleteNode(node->right, id);
        }
        else {

            if (node->left == nullptr ||
                node->right == nullptr) {

                Node* child = node->left ?
                              node->left : node->right;

                delete node;

                return child;
            }
            else {

                Node* successor = findMin(node->right);

                node->id = successor->id;
                node->name = successor->name;
                node->fieldID = successor->fieldID;
                node->planted = successor->planted;
                node->harvest = successor->harvest;

                node->right = deleteNode(
                    node->right,
                    successor->id
                );
            }
        }

        if (node == nullptr) {
            return nullptr;
        }

        node->height = 1 + maximum(
            getHeight(node->left),
            getHeight(node->right)
        );

        int balance = getBalance(node);

        // Left Left Case
        if (balance > 1 &&
            getBalance(node->left) >= 0) {

            return rightRotate(node);
        }

        // Left Right Case
        if (balance > 1 &&
            getBalance(node->left) < 0) {

            node->left = leftRotate(node->left);

            return rightRotate(node);
        }

        // Right Right Case
        if (balance < -1 &&
            getBalance(node->right) <= 0) {

            return leftRotate(node);
        }

        // Right Left Case
        if (balance < -1 &&
            getBalance(node->right) > 0) {

            node->right = rightRotate(node->right);

            return leftRotate(node);
        }

        return node;
    }

    Node* searchNode(Node* node, int id) {

        if (node == nullptr || node->id == id) {
            return node;
        }

        if (id < node->id) {
            return searchNode(node->left, id);
        }

        return searchNode(node->right, id);
    }

    bool usesField(Node* node, int fieldID) {
        if (node == nullptr) {
            return false;
        }
        return (!node->planted.empty() && node->fieldID == fieldID) ||
               usesField(node->left, fieldID) || usesField(node->right, fieldID);
    }

    int countNodes(const Node* node) const {
        if (node == nullptr) {
            return 0;
        }
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    void displayRecord(const Node* node) const {
        cout << node->id << " - " << node->name;
        if (!node->planted.empty()) {
            cout << " | Field ID: " << node->fieldID
                 << " | Planted: " << node->planted
                 << " | Expected harvest: " << node->harvest;
        }
        cout << endl;
    }

    void inorderTraversal(const Node* node) const {

        if (node == nullptr) {
            return;
        }

        inorderTraversal(node->left);

        displayRecord(node);

        inorderTraversal(node->right);
    }

    void preorderTraversal(Node* node) {

        if (node == nullptr) {
            return;
        }

        cout << node->id << " - "
             << node->name << endl;

        preorderTraversal(node->left);
        preorderTraversal(node->right);
    }

    void postorderTraversal(Node* node) {

        if (node == nullptr) {
            return;
        }

        postorderTraversal(node->left);
        postorderTraversal(node->right);

        cout << node->id << " - "
             << node->name << endl;
    }

    void destroyTree(Node* node) {

        if (node == nullptr) {
            return;
        }

        destroyTree(node->left);
        destroyTree(node->right);

        delete node;
    }

public:

    AVLTree() {
        root = nullptr;
    }

    ~AVLTree() {
        destroyTree(root);
    }

    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    bool usesField(int fieldID) {
        return usesField(root, fieldID);
    }

    bool getCrop(int id, string& name, int& fieldID, string& planted, string& harvest) {
        Node* node = searchNode(root, id);
        if (node == nullptr) {
            return false;
        }
        name = node->name;
        fieldID = node->fieldID;
        planted = node->planted;
        harvest = node->harvest;
        return true;
    }

    bool contains(int id) {
        return searchNode(root, id) != nullptr;
    }

    void insert(int id, string name, int fieldID = 0,
                string planted = "", string harvest = "") {

        if (searchNode(root, id) != nullptr) {
            cout << "Duplicate record ID.\n";
            return;
        }

        root = insertNode(root, id, name);
        Node* record = searchNode(root, id);
        record->fieldID = fieldID;
        record->planted = planted;
        record->harvest = harvest;

        cout << "AVL insertion completed.\n";
    }

    void search(int id) {

        Node* result = searchNode(root, id);

        if (result == nullptr) {
            cout << "Record not found.\n";
        }
        else {
            cout << "Record found: ";
            displayRecord(result);
        }
    }

    void remove(int id) {

        if (searchNode(root, id) == nullptr) {
            cout << "Record not found.\n";
            return;
        }

        root = deleteNode(root, id);

        cout << "Record deleted successfully.\n";
    }

    int size() const {
        return countNodes(root);
    }

    void inorder() const {
        if (root == nullptr) {
            cout << "No records available.\n";
            return;
        }
        cout << "\nAVL Inorder Traversal:\n";
        inorderTraversal(root);
    }

    void preorder() {
        cout << "\nAVL Preorder Traversal:\n";
        preorderTraversal(root);
    }

    void postorder() {
        cout << "\nAVL Postorder Traversal:\n";
        postorderTraversal(root);
    }
};
