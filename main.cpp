// Adeshina Taiwo
// CS-210 Project Three - Corner Grocer
// Main menu loop and user input handling
// Instructor: Professor Bill Chan 
// December 11, 2026 

#include "GroceryTracker.h"
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

void PrintBanner() {
    cout << "==========================================" << endl;
    cout << "      CORNER GROCER ITEM TRACKER          " << endl;
    cout << "==========================================" << endl;
}

void PrintMenu() {
    cout << "\nWhat would you like to do?" << endl;
    cout << "------------------------------------------" << endl;
    cout << "  [1] Search for an item's purchase count" << endl;
    cout << "  [2] View all items and frequencies" << endl;
    cout << "  [3] View frequency histogram" << endl;
    cout << "  [4] Exit" << endl;
    cout << "------------------------------------------" << endl;
    cout << "Enter your choice (1-4): ";
}

// Keep prompting until we get a clean integer between 1 and 4
int GetValidatedMenuChoice() {
    string input;

    while (true) {
        getline(cin, input);

        try {
            size_t parsedChars = 0;
            int choice = stoi(input, &parsedChars);

            // Reject trailing text like "2abc" as well as out-of-range numbers
            if (parsedChars == input.size() && choice >= 1 && choice <= 4) {
                return choice;
            }
            cout << "Please enter a number from 1 to 4: ";
        }
        catch (const invalid_argument&) {
            cout << "That isn't a valid number. Please enter 1, 2, 3, or 4: ";
        }
        catch (const out_of_range&) {
            cout << "Number is out of range. Please enter 1, 2, 3, or 4: ";
        }
    }
}

void HandleItemSearch(const GroceryTracker& tracker) {
    string searchItem;
    cout << "\nEnter the item name to look up: ";
    getline(cin, searchItem);

    while (searchItem.find_first_not_of(" \t\r\n") == string::npos) {
        cout << "Item name cannot be blank. Try again: ";
        getline(cin, searchItem);
    }

    int count = tracker.GetItemFrequency(searchItem);

    cout << "\n------------------------------------------" << endl;
    if (count > 0) {
        cout << "  Result: \"" << searchItem << "\" was purchased "
            << count << (count == 1 ? " time." : " times.") << endl;
    }
    else {
        cout << "  Result: \"" << searchItem << "\" was not found (0 purchases)." << endl;
    }
    cout << "------------------------------------------" << endl;
}

int main() {
    const string INPUT_FILE = "CS210_Project_Three_Input_File.txt";
    const string BACKUP_FILE = "frequency.dat";

    PrintBanner();

    GroceryTracker tracker(INPUT_FILE, BACKUP_FILE);

    // Load daily records before showing the menu
    if (!tracker.LoadItemData()) {
        cout << "\n[Error] Could not open \"" << INPUT_FILE << "\"." << endl;
        cout << "Make sure the file is in the same folder as your project." << endl;
        return 1;
    }

    cout << "Loaded " << tracker.GetTotalPurchases() << " records across "
        << tracker.GetUniqueItemCount() << " unique items." << endl;

    // Create backup file right at startup without prompting the user
    if (tracker.SaveBackupFile()) {
        cout << "Backup saved automatically to " << BACKUP_FILE << "." << endl;
    }
    else {
        cout << "[Warning] Could not create backup file \"" << BACKUP_FILE << "\"." << endl;
    }

    int choice = 0;
    while (choice != 4) {
        PrintMenu();
        choice = GetValidatedMenuChoice();

        switch (choice) {
        case 1:
            HandleItemSearch(tracker);
            break;
        case 2:
            tracker.PrintFrequencyList();
            break;
        case 3:
            tracker.PrintHistogram('*');
            break;
        case 4:
            cout << "\nThanks for using Corner Grocer Item Tracker. Goodbye!" << endl;
            break;
        }
    }

    return 0;
}