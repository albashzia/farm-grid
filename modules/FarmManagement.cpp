#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include "../data_structures/BST.cpp"
#include "../data_structures/stack.cpp"
#include "../data_structures/AVLTree.cpp"
using namespace std;

class FarmManagement {

private:
    BST farms;
    Stack& history;
    BST fields;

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

    void addFarm() {
        int id;
        string name;
        string location;

        if (!readNumber("Farm ID: ", id)) {
            return;
        }
        if (farms.contains(id)) {
            cout << "Farm ID already exists.\n";
            return;
        }
        if (readText("Farm name: ", name) && readText("Location: ", location)) {
            farms.insertFarm(id, name, location);
            history.push(UndoAction(UndoAction::RemoveFarm, id));
            cout << "Farm added successfully.\n";
        }
    }

    void addField() {
        int farmID;
        int id;
        string name;
        string input;

        if (!readNumber("Farm ID: ", farmID)) {
            return;
        }
        if (!farms.contains(farmID)) {
            cout << "Farm not found.\n";
            return;
        }
        if (!readNumber("Field ID: ", id)) {
            return;
        }
        if (fields.contains(id)) {
            cout << "Field ID already exists.\n";
            return;
        }
        if (!readText("Field name: ", name) || !readText("Area: ", input)) {
            return;
        }

        istringstream line(input);
        double area;
        char extra;
        if (!(line >> area) || (line >> extra) || !isfinite(area) || area <= 0) {
            cout << "Enter a positive area.\n";
            return;
        }

        fields.insertField(id, name, area, farmID);
        history.push(UndoAction(UndoAction::RemoveField, id));
        cout << "Field added successfully.\n";
    }

    bool deleteRecord(BST& tree, int id, UndoAction::Type type) {
        UndoAction action(type, id);
        if (!tree.getRecord(id, action.name, action.location, action.area, action.farmID)) {
            return false;
        }
        tree.remove(id);
        history.push(action);
        return true;
    }

public:
    int farmCount() const {
        return farms.size();
    }

    int fieldCount() const {
        return fields.size();
    }

    double totalArea() const {
        return fields.totalArea();
    }

    FarmManagement(Stack& stack) : history(stack) {}

    void undo(const UndoAction& action) {
        switch (action.type) {
            case UndoAction::RemoveFarm:
                farms.remove(action.id);
                break;
            case UndoAction::RestoreFarm:
                farms.insertFarm(action.id, action.name, action.location);
                break;
            case UndoAction::RemoveField:
                fields.remove(action.id);
                break;
            case UndoAction::RestoreField:
                fields.insertField(action.id, action.name, action.area, action.farmID);
                break;
            default:
                break;
        }
    }

    bool hasField(int id) {
        return fields.contains(id);
    }

    void menu(AVLTree& crops) {

        while (cin) {
            cout << "\n========== Farm & Field Management ==========\n";
            cout << "1. Add farm\n";
            cout << "2. Add field\n";
            cout << "3. Search farm\n";
            cout << "4. Search field\n";
            cout << "5. Display farms\n";
            cout << "6. Display fields\n";
            cout << "7. Delete farm\n";
            cout << "8. Delete field\n";
            cout << "9. Return to main menu\n";

            int choice;
            int id;
            if (!readNumber("Enter your choice: ", choice)) {
                continue;
            }

            switch (choice) {
                case 1:
                    addFarm();
                    break;

                case 2:
                    addField();
                    break;

                case 3:
                    if (readNumber("Farm ID: ", id)) {
                        farms.search(id);
                    }
                    break;

                case 4:
                    if (readNumber("Field ID: ", id)) {
                        fields.search(id);
                    }
                    break;

                case 5:
                    farms.displayInorder();
                    break;

                case 6:
                    fields.displayInorder();
                    break;

                case 7:
                    if (!readNumber("Farm ID: ", id)) {
                        break;
                    }
                    if (fields.hasFields(id)) {
                        cout << "Delete this farm's fields first.\n";
                    }
                    else {
                        bool removed = deleteRecord(farms, id, UndoAction::RestoreFarm);
                        cout << (removed ? "Farm deleted.\n" : "Farm not found.\n");
                    }
                    break;

                case 8:
                    if (readNumber("Field ID: ", id)) {
                        if (crops.usesField(id)) {
                            cout << "Delete this field's crops first.\n";
                            break;
                        }
                        bool removed = deleteRecord(fields, id, UndoAction::RestoreField);
                        cout << (removed ? "Field deleted.\n" : "Field not found.\n");
                    }
                    break;

                case 9:
                    return;

                default:
                    cout << "Invalid choice. Try again.\n";
            }
        }
    }
};
