// Adeshina Taiwo
// CS-210 Project Three - Corner Grocer
// Implementation for GroceryTracker file handling, lookups, and reports
// Instructor: Professor Bill Chan 
// December 11, 2026 

#include "GroceryTracker.h"
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

GroceryTracker::GroceryTracker(const string& inputFile, const string& backupFile)
    : m_inputFileName(inputFile), m_backupFileName(backupFile) {
}

// Strip extra spaces and normalize casing (e.g., " spinach " -> "Spinach")
string GroceryTracker::FormatItemName(const string& rawName) const {
    size_t start = rawName.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = rawName.find_last_not_of(" \t\r\n");
    string cleaned = rawName.substr(start, end - start + 1);

    for (size_t i = 0; i < cleaned.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(cleaned[i]);
        if (i == 0) {
            cleaned[i] = static_cast<char>(toupper(ch));
        }
        else {
            cleaned[i] = static_cast<char>(tolower(ch));
        }
    }
    return cleaned;
}

bool GroceryTracker::LoadItemData() {
    ifstream inFile(m_inputFileName);
    if (!inFile.is_open()) {
        return false;
    }

    m_itemCounts.clear();
    string item;

    // Pull each item from the daily log and tally it in the map
    while (inFile >> item) {
        string formatted = FormatItemName(item);
        if (!formatted.empty()) {
            m_itemCounts[formatted]++;
        }
    }

    inFile.close();
    return true;
}

bool GroceryTracker::SaveBackupFile() const {
    ofstream outFile(m_backupFileName);
    if (!outFile.is_open()) {
        return false;
    }

    for (const auto& entry : m_itemCounts) {
        outFile << entry.first << " " << entry.second << endl;
    }

    outFile.close();
    return true;
}

int GroceryTracker::GetItemFrequency(const string& itemName) const {
    string target = FormatItemName(itemName);

    // Using find() instead of [] so missing lookups don't get added to the map
    auto it = m_itemCounts.find(target);
    if (it != m_itemCounts.end()) {
        return it->second;
    }
    return 0;
}

void GroceryTracker::PrintFrequencyList() const {
    cout << "\n==========================================" << endl;
    cout << "        DAILY ITEM PURCHASE REPORT        " << endl;
    cout << "==========================================" << endl;
    cout << left << setw(22) << "Item" << right << setw(10) << "Sold" << endl;
    cout << "------------------------------------------" << endl;

    for (const auto& entry : m_itemCounts) {
        cout << left << setw(22) << entry.first
            << right << setw(10) << entry.second << endl;
    }

    cout << "------------------------------------------" << endl;
    cout << left << setw(22) << "Unique Items:" << right << setw(10) << GetUniqueItemCount() << endl;
    cout << left << setw(22) << "Total Purchases:" << right << setw(10) << GetTotalPurchases() << endl;
    cout << "==========================================" << endl;
}

void GroceryTracker::PrintHistogram(char symbol) const {
    cout << "\n==========================================" << endl;
    cout << "        PURCHASE FREQUENCY HISTOGRAM      " << endl;
    cout << "==========================================" << endl;

    for (const auto& entry : m_itemCounts) {
        cout << left << setw(16) << entry.first << " | "
            << string(entry.second, symbol) << " (" << entry.second << ")" << endl;
    }

    cout << "==========================================" << endl;
    cout << "  Each '" << symbol << "' represents 1 item purchased." << endl;
}

int GroceryTracker::GetUniqueItemCount() const {
    return static_cast<int>(m_itemCounts.size());
}

int GroceryTracker::GetTotalPurchases() const {
    int total = 0;
    for (const auto& entry : m_itemCounts) {
        total += entry.second;
    }
    return total;
}