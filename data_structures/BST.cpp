
#include <iostream>
#include <string>
using namespace std;

class BST {

private:

    struct Node {

        int id;
        string name;
        string location;
        double area = 0;
        int farmID = 0;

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

    Node* insertNode(Node* current, Node* record) {

        if (current == nullptr) {
            return record;
        }

        if (record->id < current->id) {
            current->left = insertNode(current->left, record);
        }
        else if (record->id > current->id) {
            current->right = insertNode(current->right, record);
        }
        else {
            delete record;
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

    bool hasFields(Node* current, int farmID) {

        if (current == nullptr) {
            return false;
        }

        return (current->area > 0 && current->farmID == farmID) ||
               hasFields(current->left, farmID) ||
               hasFields(current->right, farmID);
    }

    void displayRecord(Node* current) {

        cout << "ID: " << current->id << " | Name: " << current->name;
        if (!current->location.empty()) {
            cout << " | Location: " << current->location;
        }
        if (current->area > 0) {
            cout << " | Area: " << current->area << " | Farm ID: " << current->farmID;
        }
        cout << endl;
    }

    void inorder(Node* current) {

        if (current == nullptr) {
            return;
        }

        inorder(current->left);

        displayRecord(current);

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

    int countNodes(const Node* node) const {
        if (node == nullptr) {
            return 0;
        }
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    double sumArea(const Node* node) const {
        if (node == nullptr) {
            return 0;
        }
        return node->area + sumArea(node->left) + sumArea(node->right);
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
    int size() const {
        return countNodes(root);
    }

    double totalArea() const {
        return sumArea(root);
    }

    BST() {
        root = nullptr;
    }

    ~BST() {
        destroyTree(root);
    }

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    void insert(int id, string name) {

        root = insertNode(root, new Node(id, name));
    }

    void insertFarm(int id, string name, string location) {
        Node* farm = new Node(id, name);
        farm->location = location;
        root = insertNode(root, farm);
    }

    void insertField(int id, string name, double area, int farmID) {
        Node* field = new Node(id, name);
        field->area = area;
        field->farmID = farmID;
        root = insertNode(root, field);
    }

    bool getRecord(int id, string& name, string& location, double& area, int& farmID) {
        Node* node = searchNode(root, id);
        if (node == nullptr) {
            return false;
        }
        name = node->name;
        location = node->location;
        area = node->area;
        farmID = node->farmID;
        return true;
    }

    bool contains(int id) {
        return searchNode(root, id) != nullptr;
    }

    bool hasFields(int farmID) {
        return hasFields(root, farmID);
    }

    bool remove(int id) {

        Node* parent = nullptr;
        Node* current = root;
        while (current != nullptr && current->id != id) {
            parent = current;
            current = id < current->id ? current->left : current->right;
        }

        if (current == nullptr) {
            return false;
        }

        Node* replacement = current->right;
        if (replacement == nullptr) {
            replacement = current->left;
        }
        else {
            // Attach the left subtree below the smallest larger record.
            Node* smallest = replacement;
            while (smallest->left != nullptr) {
                smallest = smallest->left;
            }
            smallest->left = current->left;
        }

        if (parent == nullptr) {
            root = replacement;
        }
        else if (parent->left == current) {
            parent->left = replacement;
        }
        else {
            parent->right = replacement;
        }

        delete current;
        return true;
    }

    void search(int id) {

        Node* result = searchNode(root, id);

        if (result == nullptr) {

            cout << "Record not found.\n";

        }
        else {

            cout << "Record found!\n";
            displayRecord(result);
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
