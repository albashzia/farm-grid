#include <iostream>
#include <sstream>
#include <string>
#include "InventoryManagement.cpp"
using namespace std;

class SearchingSorting {

private:
    using Resource = InventoryManagement::Resource;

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

    void linearSearch(const Resource items[], int count) {
        cout << "Resource name: ";
        string name;
        if (!getline(cin, name)) {
            return;
        }
        if (name.find_first_not_of(" \t\r\v\f") == string::npos) {
            cout << "Name cannot be empty.\n";
            return;
        }

        bool found = false;
        for (int i = 0; i < count; i++) {
            if (items[i].name == name) {
                InventoryManagement::displayResource(items[i]);
                found = true;
            }
        }
        if (!found) {
            cout << "Resource not found.\n";
        }
    }

    void binarySearch(const Resource items[], int count, int id) {
        int low = 0;
        int high = count - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (items[mid].id == id) {
                InventoryManagement::displayResource(items[mid]);
                return;
            }
            if (items[mid].id < id) {
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }
        cout << "Resource not found.\n";
    }

    void swapRecords(Resource& a, Resource& b) {
        Resource temp = a;
        a = b;
        b = temp;
    }

    void bubbleSort(Resource items[], int count) {
        for (int end = count - 1; end > 0; end--) {
            bool swapped = false;
            for (int i = 0; i < end; i++) {
                if (items[i].id > items[i + 1].id) {
                    swapRecords(items[i], items[i + 1]);
                    swapped = true;
                }
            }
            if (!swapped) {
                break;
            }
        }
    }

    void selectionSort(Resource items[], int count) {
        for (int i = 0; i < count - 1; i++) {
            int smallest = i;
            for (int j = i + 1; j < count; j++) {
                if (items[j].quantity < items[smallest].quantity) {
                    smallest = j;
                }
            }
            if (smallest != i) {
                swapRecords(items[i], items[smallest]);
            }
        }
    }

    void insertionSort(Resource items[], int count) {
        for (int i = 1; i < count; i++) {
            Resource current = items[i];
            int j = i - 1;
            while (j >= 0 && items[j].name > current.name) {
                items[j + 1] = items[j];
                j--;
            }
            items[j + 1] = current;
        }
    }

public:
    void menu(const InventoryManagement& inventory) {
        int count = inventory.size();
        if (count == 0) {
            cout << "Inventory is empty.\n";
            return;
        }

        Resource* copy = new Resource[count];
        while (cin) {
            cout << "\n========== Searching & Sorting ==========\n";
            cout << "1. Linear search by name\n";
            cout << "2. Binary search by ID\n";
            cout << "3. Bubble sort by ID\n";
            cout << "4. Selection sort by quantity\n";
            cout << "5. Insertion sort by name\n";
            cout << "6. Return to main menu\n";

            int choice;
            if (!readNumber("Enter your choice: ", choice)) {
                continue;
            }
            if (choice == 6) {
                break;
            }
            if (choice < 1 || choice > 5) {
                cout << "Invalid choice. Try again.\n";
                continue;
            }
            if (choice == 1) {
                linearSearch(inventory.records(), count);
                continue;
            }

            for (int i = 0; i < count; i++) {
                copy[i] = inventory.records()[i];
            }
            if (choice == 2) {
                int id;
                if (readNumber("Resource ID: ", id)) {
                    bubbleSort(copy, count);
                    binarySearch(copy, count, id);
                }
                continue;
            }
            if (choice == 3) {
                bubbleSort(copy, count);
            }
            else if (choice == 4) {
                selectionSort(copy, count);
            }
            else {
                insertionSort(copy, count);
            }
            for (int i = 0; i < count; i++) {
                InventoryManagement::displayResource(copy[i]);
            }
        }
        delete[] copy;
    }
};
