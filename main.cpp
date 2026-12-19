
#include <iostream>
#include <sstream>
#include <string>
#include "modules/IrrigationManagement.cpp"
#include "modules/TaskManagement.cpp"
#include "modules/InfrastructureManagement.cpp"
#include "modules/CropManagement.cpp"
#include "modules/SearchingSorting.cpp"
using namespace std;

void undoLast(Stack& history, FarmManagement& management, AVLTree& crops,
              InventoryManagement& inventory) {
    UndoAction action;
    if (!history.pop(action)) {
        return;
    }

    switch (action.type) {
        case UndoAction::RemoveFarm:
        case UndoAction::RestoreFarm:
        case UndoAction::RemoveField:
        case UndoAction::RestoreField:
            management.undo(action);
            break;

        case UndoAction::RemoveCrop:
            crops.remove(action.id);
            break;

        case UndoAction::RestoreCrop:
            crops.insert(action.id, action.name, action.fieldID, action.planted, action.harvest);
            break;

        case UndoAction::RemoveResource:
        case UndoAction::RestoreResource:
        case UndoAction::RestoreStock:
            inventory.undo(action);
            break;
    }
    cout << "Operation undone for ID " << action.id << ".\n";
}

int main() {

    IrrigationManagement irrigation;
    TaskManagement scheduling;
    InfrastructureManagement infrastructure;
    Stack history;
    FarmManagement management(history);
    AVLTree crops;
    CropManagement cropManagement(history);
    InventoryManagement inventory(history);
    SearchingSorting algorithms;

    while (true) {

        cout << "\n========== FARMGRID ==========\n";
        cout << "1. Farm & Field Management\n";
        cout << "2. Crop Management\n";
        cout << "3. Resource & Inventory Management\n";
        cout << "4. Irrigation Management\n";
        cout << "5. Farm Operations & Scheduling\n";
        cout << "6. Farm Infrastructure\n";
        cout << "7. Searching & Sorting\n";
        cout << "8. Reports & Analytics\n";
        cout << "9. Undo last farm, field, crop or inventory change\n";
        cout << "0. Exit\n";
        cout << "==============================\n";

        cout << "Enter your choice: ";
        string input;
        if (!getline(cin, input)) {
            break;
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
                management.menu(crops);
                break;

            case 2:
                cropManagement.menu(crops, management);
                break;

            case 3:
                inventory.menu();
                break;

            case 4:
                irrigation.menu();
                break;

            case 5:
                scheduling.menu();
                break;

            case 6:
                infrastructure.menu();
                break;

            case 7:
                algorithms.menu(inventory);
                break;

            case 8:
                cout << "Reports & Analytics selected.\n";
                break;

            case 9:
                undoLast(history, management, crops, inventory);
                break;

            case 0:
                cout << "Exiting FarmGrid. Goodbye!\n";
                return 0;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    }

    return 0;
}
