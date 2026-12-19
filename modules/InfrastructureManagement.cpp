#include <iostream>
#include <sstream>
#include <string>
#include "../data_structures/graph.cpp"
using namespace std;

class InfrastructureManagement {

private:
    Graph farm;

    bool readLocation(string prompt, string& name) {

        cout << prompt;
        if (!getline(cin, name)) {
            return false;
        }

        if (name.find_first_not_of(" \t\r\v\f") == string::npos) {
            cout << "Location cannot be empty.\n";
            return false;
        }

        return true;
    }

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

    void manageConnection(bool adding) {

        string source;
        string destination;
        if (!readLocation("Source: ", source) ||
            !readLocation("Destination: ", destination)) {
            return;
        }

        if (!adding) {
            farm.removeConnection(source, destination);
            return;
        }

        int distance;
        if (readNumber("Distance in feet: ", distance)) {
            farm.addConnection(source, destination, distance);
        }
    }

public:
    const Graph& graph() const {
        return farm;
    }

    void menu() {

        while (cin) {

            cout << "\n========== Farm Infrastructure ==========\n";
            cout << "1. Add location\n";
            cout << "2. Add connection\n";
            cout << "3. Remove connection\n";
            cout << "4. Display infrastructure\n";
            cout << "5. Breadth-first traversal (BFS)\n";
            cout << "6. Depth-first traversal (DFS)\n";
            cout << "7. Shortest paths (Dijkstra)\n";
            cout << "0. Return to main menu\n";

            int choice;
            if (!readNumber("Enter your choice: ", choice)) {
                continue;
            }

            string location;
            switch (choice) {

                case 1:
                    if (readLocation("Location name: ", location)) {
                        farm.addLocation(location);
                    }
                    break;

                case 2:
                    manageConnection(true);
                    break;

                case 3:
                    manageConnection(false);
                    break;

                case 4:
                    farm.displayGraph();
                    break;

                case 5:
                case 6:
                case 7:
                    if (!readLocation("Starting location: ", location)) {
                        break;
                    }

                    if (choice == 5) {
                        farm.BFS(location);
                    }
                    else if (choice == 6) {
                        farm.DFS(location);
                    }
                    else {
                        farm.dijkstra(location);
                    }
                    break;

                case 0:
                    return;

                default:
                    cout << "Invalid choice. Try again.\n";
            }
        }
    }
};
