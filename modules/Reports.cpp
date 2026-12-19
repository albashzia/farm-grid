#include <iostream>
#include <sstream>
#include <string>
#include "IrrigationManagement.cpp"
#include "TaskManagement.cpp"
#include "InfrastructureManagement.cpp"
#include "CropManagement.cpp"
#include "SearchingSorting.cpp"
using namespace std;

class Reports {

private:
    void farmReport(const FarmManagement& farms) {
        cout << "Total farms: " << farms.farmCount() << endl;
        cout << "Total fields: " << farms.fieldCount() << endl;
        cout << "Total field area: " << farms.totalArea() << endl;
    }

    void inventoryReport(const InventoryManagement& inventory, bool details) {
        int empty = 0;
        cout << "Total resources: " << inventory.size() << endl;
        for (int i = 0; i < inventory.size(); i++) {
            const InventoryManagement::Resource& item = inventory.records()[i];
            if (item.quantity == 0) {
                empty++;
                if (details) {
                    cout << "[Out of stock] ";
                }
            }
            if (details) {
                InventoryManagement::displayResource(item);
            }
        }
        cout << "Out-of-stock resources: " << empty << endl;
    }

    void infrastructureReport(const Graph& graph) {
        cout << "Total locations: " << graph.locationCount() << endl;
        cout << "Total connections: " << graph.connectionCount() << endl;
    }

public:
    void menu(const FarmManagement& farms, const AVLTree& crops,
              const InventoryManagement& inventory, const IrrigationQueue& requests,
              const MinHeap& tasks, const Graph& graph) {
        while (cin) {
            cout << "\n========== Reports & Analytics ==========\n";
            cout << "1. Farm and Field Report\n";
            cout << "2. Crop Report\n";
            cout << "3. Inventory Report\n";
            cout << "4. Irrigation Report\n";
            cout << "5. Task Scheduling Report\n";
            cout << "6. Infrastructure Report\n";
            cout << "7. Overall Farm Summary\n";
            cout << "8. Return to main menu\n";
            cout << "Enter your choice: ";

            string input;
            if (!getline(cin, input)) {
                return;
            }
            istringstream line(input);
            int choice;
            char extra;
            if (!(line >> choice) || (line >> extra) || choice < 1 || choice > 8) {
                cout << "Invalid choice. Try again.\n";
                continue;
            }
            if (choice == 8) {
                return;
            }

            cout << endl;
            switch (choice) {
                case 1:
                    farmReport(farms);
                    break;

                case 2:
                    cout << "Total crops: " << crops.size() << endl;
                    crops.inorder();
                    break;

                case 3:
                    inventoryReport(inventory, true);
                    break;

                case 4:
                    cout << "Pending irrigation requests: " << requests.size() << endl;
                    if (!requests.isEmpty()) {
                        cout << "Next request: " << requests.peek() << endl;
                    }
                    requests.display();
                    break;

                case 5:
                    cout << "Pending tasks: " << tasks.size() << endl;
                    tasks.peek();
                    if (!tasks.isEmpty()) {
                        tasks.display();
                    }
                    break;

                case 6:
                    infrastructureReport(graph);
                    break;

                case 7:
                    cout << "--- Overall Farm Summary ---\n";
                    farmReport(farms);
                    cout << "Total crops: " << crops.size() << endl;
                    inventoryReport(inventory, false);
                    cout << "Pending irrigation requests: " << requests.size() << endl;
                    cout << "Pending tasks: " << tasks.size() << endl;
                    infrastructureReport(graph);
                    break;
            }
        }
    }
};
