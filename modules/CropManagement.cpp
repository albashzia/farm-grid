#include <iostream>
#include <sstream>
#include <string>
#include "FarmManagement.cpp"
using namespace std;

class CropManagement {

private:
    Stack& history;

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

    bool validDate(string date) {
        if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
            return false;
        }
        for (int i = 0; i < 10; i++) {
            if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) {
                return false;
            }
        }

        int year = stoi(date.substr(0, 4));
        int month = stoi(date.substr(5, 2));
        int day = stoi(date.substr(8, 2));
        int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)) {
            days[2] = 29;
        }
        return year > 0 && month >= 1 && month <= 12 && day >= 1 && day <= days[month];
    }

    void addCrop(AVLTree& crops, FarmManagement& farms) {
        int id;
        int fieldID;
        string name;
        string planted;
        string harvest;

        if (!readNumber("Crop ID: ", id)) {
            return;
        }
        if (crops.contains(id)) {
            cout << "Crop ID already exists.\n";
            return;
        }
        cout << "Crop name: ";
        if (!getline(cin, name)) {
            return;
        }
        if (name.find_first_not_of(" \t\r\v\f") == string::npos) {
            cout << "Crop name cannot be empty.\n";
            return;
        }
        if (!readNumber("Field ID: ", fieldID)) {
            return;
        }
        if (!farms.hasField(fieldID)) {
            cout << "Field not found.\n";
            return;
        }

        cout << "Planting date (YYYY-MM-DD): ";
        if (!getline(cin, planted) || !validDate(planted)) {
            cout << "Invalid planting date.\n";
            return;
        }
        cout << "Expected harvest date (YYYY-MM-DD): ";
        if (!getline(cin, harvest) || !validDate(harvest) || harvest < planted) {
            cout << "Enter a valid harvest date on or after planting.\n";
            return;
        }
        crops.insert(id, name, fieldID, planted, harvest);
        history.push(UndoAction(UndoAction::RemoveCrop, id));
    }

public:
    CropManagement(Stack& stack) : history(stack) {}

    void menu(AVLTree& crops, FarmManagement& farms) {
        while (cin) {
            cout << "\n========== Crop Management ==========\n";
            cout << "1. Add crop\n";
            cout << "2. Search crop\n";
            cout << "3. Display all crops\n";
            cout << "4. Delete crop\n";
            cout << "5. Return to main menu\n";

            int choice;
            int id;
            if (!readNumber("Enter your choice: ", choice)) {
                continue;
            }

            switch (choice) {
                case 1:
                    addCrop(crops, farms);
                    break;

                case 2:
                    if (readNumber("Crop ID: ", id)) {
                        crops.search(id);
                    }
                    break;

                case 3:
                    crops.inorder();
                    break;

                case 4:
                    if (readNumber("Crop ID: ", id)) {
                        UndoAction action(UndoAction::RestoreCrop, id);
                        if (!crops.getCrop(id, action.name, action.fieldID,
                                           action.planted, action.harvest)) {
                            cout << "Record not found.\n";
                            break;
                        }
                        crops.remove(id);
                        history.push(action);
                    }
                    break;

                case 5:
                    return;

                default:
                    cout << "Invalid choice. Try again.\n";
            }
        }
    }
};
