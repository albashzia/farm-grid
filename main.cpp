
#include <iostream>
#include <sstream>
#include <string>
#include "modules/IrrigationManagement.cpp"
#include "modules/TaskManagement.cpp"
#include "modules/InfrastructureManagement.cpp"
#include "modules/CropManagement.cpp"
#include "modules/InventoryManagement.cpp"
using namespace std;

int main() {

    IrrigationManagement irrigation;
    TaskManagement scheduling;
    InfrastructureManagement infrastructure;
    FarmManagement management;
    AVLTree crops;
    CropManagement cropManagement;
    InventoryManagement inventory;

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
                cout << "Searching & Sorting selected.\n";
                break;

            case 8:
                cout << "Reports & Analytics selected.\n";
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
