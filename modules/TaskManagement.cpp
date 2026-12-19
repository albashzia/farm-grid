#include <iostream>
#include <sstream>
#include <string>
#include "../data_structures/MinHeap.cpp"
using namespace std;

class TaskManagement {

private:
    MinHeap tasks;

    bool readNumber(string prompt, int& value) {

        cout << prompt;
        string input;
        if (!getline(cin, input)) {
            return false;
        }

        istringstream line(input);
        char extra;
        if (!(line >> value) || (line >> extra)) {
            cout << "Enter a whole number.\n";
            return false;
        }

        return true;
    }

    void addTask() {

        int id;
        int priority;
        string description;

        if (!readNumber("Enter task ID: ", id)) {
            return;
        }

        if (!readNumber("Enter priority (1 is highest): ", priority)) {
            return;
        }

        if (priority <= 0) {
            cout << "Priority must be greater than zero.\n";
            return;
        }

        cout << "Enter task description: ";
        if (!getline(cin, description)) {
            return;
        }

        if (description.find_first_not_of(" \t\r\v\f") == string::npos) {
            cout << "Description cannot be empty.\n";
            return;
        }

        tasks.insert(id, priority, description);
    }

public:
    const MinHeap& pendingTasks() const {
        return tasks;
    }

    void menu() {

        while (cin) {

            cout << "\n========== Farm Operations & Scheduling ==========\n";
            cout << "1. Add task\n";
            cout << "2. Process highest priority task\n";
            cout << "3. View highest priority task\n";
            cout << "4. Display pending tasks (" << tasks.size() << ")\n";
            cout << "0. Return to main menu\n";

            int choice;
            if (!readNumber("Enter your choice: ", choice)) {
                continue;
            }

            switch (choice) {

                case 1:
                    addTask();
                    break;

                case 2:
                    tasks.extractMin();
                    break;

                case 3:
                    tasks.peek();
                    break;

                case 4:
                    tasks.display();
                    break;

                case 0:
                    return;

                default:
                    cout << "Invalid choice. Try again.\n";
            }
        }
    }
};
