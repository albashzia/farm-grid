#include <iostream>
#include <sstream>
#include <string>
#include "../data_structures/queue.cpp"
using namespace std;

class IrrigationManagement {

private:
    IrrigationQueue requests;

    void addRequest() {

        if (requests.isFull()) {
            cout << "Irrigation queue is full.\n";
            return;
        }

        cout << "Enter irrigation request: ";
        string request;

        if (!getline(cin, request)) {
            return;
        }

        if (request.find_first_not_of(" \t\r\v\f") == string::npos) {
            cout << "Request cannot be empty.\n";
            return;
        }

        requests.enqueue(request);
    }

public:
    const IrrigationQueue& pendingRequests() const {
        return requests;
    }

    void menu() {

        while (cin) {

            cout << "\n========== Irrigation Management ==========\n";
            cout << "1. Add irrigation request\n";
            cout << "2. Process next request\n";
            cout << "3. View next request\n";
            cout << "4. Display pending requests (" << requests.size() << ")\n";
            cout << "0. Return to main menu\n";
            cout << "Enter your choice: ";

            string input;
            if (!getline(cin, input)) {
                return;
            }

            istringstream line(input);
            int choice;
            char extra;

            if (!(line >> choice) || (line >> extra)) {
                cout << "Invalid choice. Try again.\n";
                continue;
            }

            switch (choice) {

                case 1:
                    addRequest();
                    break;

                case 2:
                    requests.dequeue();
                    break;

                case 3:
                    if (requests.isEmpty()) {
                        cout << "No pending irrigation requests.\n";
                    }
                    else {
                        cout << "Next request: " << requests.peek() << endl;
                    }
                    break;

                case 4:
                    requests.display();
                    break;

                case 0:
                    return;

                default:
                    cout << "Invalid choice. Try again.\n";
            }
        }
    }
};
