
#include <iostream>
#include <string>
using namespace std;

class Stack {

private:
    string* items;
    int capacity;
    int topIndex;

public:

    Stack(int size = 100) {
        capacity = size;
        items = new string[capacity];
        topIndex = -1;
    }

    ~Stack() {
        delete[] items;
    }

    bool isEmpty() {
        return topIndex == -1;
    }

    bool isFull() {
        return topIndex == capacity - 1;
    }

    void push(string value) {

        if (isFull()) {
            cout << "Undo history is full.\n";
            return;
        }

        items[++topIndex] = value;
        cout << "Operation added to undo history.\n";
    }

    bool pop(string& value) {

        if (isEmpty()) {
            cout << "No operations available to undo.\n";
            return false;
        }

        value = items[topIndex--];
        return true;
    }

    bool peek(string& value) {

        if (isEmpty()) {
            return false;
        }

        value = items[topIndex];
        return true;
    }

    void display() {

        if (isEmpty()) {
            cout << "Undo history is empty.\n";
            return;
        }

        cout << "\n--- Undo History ---\n";

        for (int i = topIndex; i >= 0; i--) {
            cout << items[i] << endl;
        }
    }

    int size() {
        return topIndex + 1;
    }
};
