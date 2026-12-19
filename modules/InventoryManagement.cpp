#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <limits>
#include "../data_structures/stack.cpp"
using namespace std;

class InventoryManagement {

public:
    struct Resource {
        int id;
        string name;
        double quantity;
        string unit;
    };

    int size() const {
        return count;
    }

    const Resource* records() const {
        return items;
    }

private:
    Stack& history;
    int capacity = 10;
    int count = 0;
    Resource* items = new Resource[capacity];

    void resize() {
        int newCapacity = capacity * 2;
        Resource* larger = new Resource[newCapacity];
        for (int i = 0; i < count; i++) {
            larger[i] = items[i];
        }
        delete[] items;
        items = larger;
        capacity = newCapacity;
    }

    int findResource(int id) {
        for (int i = 0; i < count; i++) {
            if (items[i].id == id) {
                return i;
            }
        }
        return -1;
    }

    bool readText(string prompt, string& value) {
        cout << prompt;
        if (!getline(cin, value)) {
            return false;
        }
        if (value.find_first_not_of(" \t\r\v\f") == string::npos) {
            cout << "Value cannot be empty.\n";
            return false;
        }
        return true;
    }

    bool readNumber(string prompt, int& value) {
        string input;
        if (!readText(prompt, input)) {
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

    bool readQuantity(double& quantity) {
        string input;
        if (!readText("Quantity: ", input)) {
            return false;
        }
        istringstream line(input);
        char extra;
        if (!(line >> quantity) || (line >> extra) || !isfinite(quantity) || quantity < 0) {
            cout << "Enter a non-negative quantity.\n";
            return false;
        }
        return true;
    }

    void addResource(int id) {
        if (findResource(id) != -1) {
            cout << "Resource ID already exists.\n";
            return;
        }

        Resource item;
        item.id = id;
        if (!readText("Resource name: ", item.name) ||
            !readQuantity(item.quantity) || !readText("Unit: ", item.unit)) {
            return;
        }

        if (count == capacity) {
            resize();
        }
        items[count++] = item;
        history.push(UndoAction(UndoAction::RemoveResource, id));
        cout << "Resource added successfully.\n";
    }

public:
    static void displayResource(const Resource& item) {
        cout << "ID: " << item.id << " | Name: " << item.name
             << " | Quantity: " << item.quantity << " " << item.unit << endl;
    }

private:
    void displayInventory() {
        if (count == 0) {
            cout << "Inventory is empty.\n";
            return;
        }
        for (int i = 0; i < count; i++) {
            displayResource(items[i]);
        }
    }

    void updateStock(Resource& item, bool restock) {
        double amount;
        if (!readQuantity(amount)) {
            return;
        }
        if (amount == 0) {
            cout << "Quantity must be greater than zero.\n";
            return;
        }
        // Treat rounding noise from decimal stock changes as an exact withdrawal.
        if (!restock && abs(amount - item.quantity) <=
            4 * numeric_limits<double>::epsilon() * item.quantity) {
            amount = item.quantity;
        }
        if (!restock && amount > item.quantity) {
            cout << "Insufficient stock.\n";
            return;
        }

        double updated = restock ? item.quantity + amount : item.quantity - amount;
        if (!isfinite(updated) || updated == item.quantity) {
            cout << "Quantity change is outside the supported range.\n";
            return;
        }
        UndoAction action(UndoAction::RestoreStock, item.id);
        action.quantity = item.quantity;
        item.quantity = updated;
        history.push(action);
        displayResource(item);
    }

    void removeAt(int index) {
        for (int i = index; i < count - 1; i++) {
            items[i] = items[i + 1];
        }
        count--;
    }

    void deleteResource(int index) {
        UndoAction action(UndoAction::RestoreResource, items[index].id);
        action.index = index;
        action.name = items[index].name;
        action.quantity = items[index].quantity;
        action.unit = items[index].unit;
        removeAt(index);
        history.push(action);
        cout << "Resource deleted successfully.\n";
    }

public:
    InventoryManagement(Stack& stack) : history(stack) {}

    void undo(const UndoAction& action) {
        if (action.type == UndoAction::RestoreResource) {
            // Later changes have already been undone, so the deleted slot fits.
            for (int i = count; i > action.index; i--) {
                items[i] = items[i - 1];
            }
            items[action.index] = {action.id, action.name, action.quantity, action.unit};
            count++;
        }
        else if (action.type == UndoAction::RemoveResource) {
            removeAt(findResource(action.id));
        }
        else if (action.type == UndoAction::RestoreStock) {
            items[findResource(action.id)].quantity = action.quantity;
        }
    }
    InventoryManagement(const InventoryManagement&) = delete;
    InventoryManagement& operator=(const InventoryManagement&) = delete;

    ~InventoryManagement() {
        delete[] items;
    }

    void menu() {
        while (cin) {
            cout << "\n========== Resource & Inventory Management ==========\n";
            cout << "1. Add resource\n";
            cout << "2. Search resource\n";
            cout << "3. Display inventory\n";
            cout << "4. Restock resource\n";
            cout << "5. Consume resource\n";
            cout << "6. Delete resource\n";
            cout << "7. Return to main menu\n";

            int choice;
            if (!readNumber("Enter your choice: ", choice)) {
                continue;
            }
            if (choice == 7) {
                return;
            }
            if (choice == 3) {
                displayInventory();
                continue;
            }
            if (choice < 1 || choice > 6) {
                cout << "Invalid choice. Try again.\n";
                continue;
            }

            int id;
            if (!readNumber("Resource ID: ", id)) {
                continue;
            }
            if (choice == 1) {
                addResource(id);
                continue;
            }

            int index = findResource(id);
            if (index == -1) {
                cout << "Resource not found.\n";
                continue;
            }
            switch (choice) {
                case 2:
                    displayResource(items[index]);
                    break;

                case 4:
                case 5:
                    updateStock(items[index], choice == 4);
                    break;

                case 6:
                    deleteResource(index);
                    break;
            }
        }
    }
};
