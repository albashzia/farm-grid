
#include <iostream>
using namespace std;

int main() {

    int choice;

    do {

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
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "Farm & Field Management selected.\n";
                break;

            case 2:
                cout << "Crop Management selected.\n";
                break;

            case 3:
                cout << "Resource & Inventory Management selected.\n";
                break;

            case 4:
                cout << "Irrigation Management selected.\n";
                break;

            case 5:
                cout << "Farm Operations & Scheduling selected.\n";
                break;

            case 6:
                cout << "Farm Infrastructure selected.\n";
                break;

            case 7:
                cout << "Searching & Sorting selected.\n";
                break;

            case 8:
                cout << "Reports & Analytics selected.\n";
                break;

            case 0:
                cout << "Exiting FarmGrid. Goodbye!\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
