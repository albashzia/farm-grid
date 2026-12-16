
#include <iostream>
#include <string>
using namespace std;

class BST {

private:

    struct Node {

        int id;
        string name;

        Node* left;
        Node* right;

        Node(int recordID, string recordName) {

            id = recordID;
            name = recordName;

            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;

    Node* insertNode(Node* current, int id, string name) {

        if (current == nullptr) {
            return new Node(id, name);
        }

        if (id < current->id) {

            current->left = insertNode(
                current->left, id, name
            );

        }
        else if (id > current->id) {

            current->right = insertNode(
                current->right, id, name
            );

        }
        else {
            cout << "Record ID already exists.\n";
        }

        return current;
    }

    Node* searchNode(Node* current, int id) {

        if (current == nullptr || current->id == id) {
            return current;
        }

        if (id < current->id) {
            return searchNode(current->left, id);
        }

        return searchNode(current->right, id);
    }

    void inorder(Node* current) {

        if (current == nullptr) {
            return;
        }

        inorder(current->left);

        cout << "ID: " << current->id
             << " | Name: " << current->name << endl;

        inorder(current->right);
    }

    void preorder(Node* current) {

        if (current == nullptr) {
            return;
        }

        cout << current->id << " ";

        preorder(current->left);
        preorder(current->right);
    }

    void postorder(Node* current) {

        if (current == nullptr) {
            return;
        }

        postorder(current->left);
        postorder(current->right);

        cout << current->id << " ";
    }

    void destroyTree(Node* current) {

        if (current == nullptr) {
            return;
        }

        destroyTree(current->left);
        destroyTree(current->right);

        delete current;
    }

public:

    BST() {
        root = nullptr;
    }

    ~BST() {
        destroyTree(root);
    }

    void insert(int id, string name) {

        root = insertNode(root, id, name);
    }

    void search(int id) {

        Node* result = searchNode(root, id);

        if (result == nullptr) {

            cout << "Record not found.\n";

        }
        else {

            cout << "Record found!\n";
            cout << "ID: " << result->id << endl;
            cout << "Name: " << result->name << endl;
        }
    }

    void displayInorder() {

        if (root == nullptr) {
            cout << "BST is empty.\n";
            return;
        }

        cout << "\n--- BST Inorder Traversal ---\n";

        inorder(root);
    }

    void displayPreorder() {

        cout << "\nPreorder: ";

        preorder(root);

        cout << endl;
    }

    void displayPostorder() {

        cout << "\nPostorder: ";

        postorder(root);

        cout << endl;
    }
};
