
#include <iostream>
#include <string>
using namespace std;

class MinHeap {

private:

    struct Task {
        int taskID;
        int priority;
        string description;
    };

    Task* heap;

    int capacity;
    int heapSize;

    void swap(Task& a, Task& b) {

        Task temp = a;
        a = b;
        b = temp;
    }

    void heapifyUp(int index) {

        while (index > 0) {

            int parent = (index - 1) / 2;

            if (heap[index].priority < heap[parent].priority) {

                swap(heap[index], heap[parent]);

                index = parent;
            }
            else {
                break;
            }
        }
    }

    void heapifyDown(int index) {

        while (true) {

            int left = 2 * index + 1;
            int right = 2 * index + 2;

            int smallest = index;

            if (left < heapSize &&
                heap[left].priority < heap[smallest].priority) {

                smallest = left;
            }

            if (right < heapSize &&
                heap[right].priority < heap[smallest].priority) {

                smallest = right;
            }

            if (smallest != index) {

                swap(heap[index], heap[smallest]);

                index = smallest;
            }
            else {
                break;
            }
        }
    }

    void resize() {

        int newCapacity = capacity * 2;

        Task* newHeap = new Task[newCapacity];

        for (int i = 0; i < heapSize; i++) {
            newHeap[i] = heap[i];
        }

        delete[] heap;

        heap = newHeap;
        capacity = newCapacity;
    }

public:

    MinHeap() {

        capacity = 10;
        heapSize = 0;

        heap = new Task[capacity];
    }

    ~MinHeap() {

        delete[] heap;
    }

    bool isEmpty() const {

        return heapSize == 0;
    }

    int size() const {

        return heapSize;
    }

    void insert(int id, int priority, string description) {

        if (priority <= 0) {
            cout << "Priority must be greater than zero.\n";
            return;
        }

        if (heapSize == capacity) {
            resize();
        }

        int index = heapSize;

        heap[index].taskID = id;
        heap[index].priority = priority;
        heap[index].description = description;

        heapSize++;

        heapifyUp(index);

        cout << "Task added successfully.\n";
    }

    void peek() const {

        if (isEmpty()) {
            cout << "No pending tasks.\n";
            return;
        }

        cout << "\n--- Highest Priority Task ---\n";

        cout << "Task ID: " << heap[0].taskID << endl;
        cout << "Priority: " << heap[0].priority << endl;
        cout << "Description: " << heap[0].description << endl;
    }

    void extractMin() {

        if (isEmpty()) {
            cout << "No pending tasks.\n";
            return;
        }

        cout << "\nProcessing Task:\n";

        cout << "Task ID: " << heap[0].taskID << endl;
        cout << "Priority: " << heap[0].priority << endl;
        cout << "Description: " << heap[0].description << endl;

        heap[0] = heap[heapSize - 1];

        heapSize--;

        if (heapSize > 0) {
            heapifyDown(0);
        }
    }

    void display() const {

        if (isEmpty()) {
            cout << "No pending tasks.\n";
            return;
        }

        cout << "\n--- Farm Task Heap ---\n";

        for (int i = 0; i < heapSize; i++) {

            cout << "Task ID: " << heap[i].taskID
                 << " | Priority: " << heap[i].priority
                 << " | Description: " << heap[i].description
                 << endl;
        }
    }
};
