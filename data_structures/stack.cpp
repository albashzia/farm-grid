
#pragma once
#include <iostream>
#include <string>
using namespace std;

struct UndoAction {
    enum Type {
        RemoveFarm, RestoreFarm, RemoveField, RestoreField,
        RemoveCrop, RestoreCrop, RemoveResource, RestoreResource, RestoreStock
    };

    Type type;
    int id;
    string name;
    string location;
    int farmID = 0;
    double area = 0;
    int fieldID = 0;
    string planted;
    string harvest;
    int index = 0;
    string unit;
    double quantity = 0;

    UndoAction(Type action = RemoveFarm, int recordID = 0) {
        type = action;
        id = recordID;
    }
};

class Stack {

private:
    UndoAction* items;
    int capacity;
    int topIndex;

public:

    Stack(int size = 100) {
        capacity = size > 0 ? size : 100;
        items = new UndoAction[capacity];
        topIndex = -1;
    }

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    ~Stack() {
        delete[] items;
    }

    bool isEmpty() {
        return topIndex == -1;
    }

    bool isFull() {
        return topIndex == capacity - 1;
    }

    void push(const UndoAction& value) {

        if (isFull()) {
            UndoAction* larger = new UndoAction[capacity * 2];
            for (int i = 0; i < capacity; i++) {
                larger[i] = items[i];
            }
            delete[] items;
            items = larger;
            capacity *= 2;
        }

        items[++topIndex] = value;
        cout << "Operation added to undo history.\n";
    }

    bool pop(UndoAction& value) {

        if (isEmpty()) {
            cout << "No operations available to undo.\n";
            return false;
        }

        value = items[topIndex--];
        return true;
    }

    bool peek(UndoAction& value) {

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
            cout << "Record ID: " << items[i].id << endl;
        }
    }

    int size() {
        return topIndex + 1;
    }
};
