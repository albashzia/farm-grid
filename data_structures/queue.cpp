
#include <iostream>
#include <string>
using namespace std;

class IrrigationQueue {

private:
    static const int MAX_SIZE = 100;

    string requests[MAX_SIZE];

    int front;
    int rear;
    int count;

public:

    IrrigationQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool isEmpty() const {
        return count == 0;
    }

    bool isFull() {
        return count == MAX_SIZE;
    }

    void enqueue(string request) {

        if (isFull()) {
            cout << "Irrigation queue is full.\n";
            return;
        }

        rear = (rear + 1) % MAX_SIZE;

        requests[rear] = request;

        count++;

        cout << "Irrigation request added successfully.\n";
    }

    void dequeue() {

        if (isEmpty()) {
            cout << "No irrigation requests available.\n";
            return;
        }

        cout << "Processing irrigation request: "
             << requests[front] << endl;

        front = (front + 1) % MAX_SIZE;

        count--;
    }

    string peek() const {

        if (isEmpty()) {
            return "";
        }

        return requests[front];
    }

    void display() const {

        if (isEmpty()) {
            cout << "No pending irrigation requests.\n";
            return;
        }

        cout << "\n--- Irrigation Requests ---\n";

        for (int i = 0; i < count; i++) {

            int index = (front + i) % MAX_SIZE;

            cout << i + 1 << ". "
                 << requests[index] << endl;
        }
    }

    int size() const {
        return count;
    }
};
