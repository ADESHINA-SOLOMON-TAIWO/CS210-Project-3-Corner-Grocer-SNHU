#pragma once
// Adeshina Taiwo
// CS-210 Project Three - Corner Grocer
// Header for the GroceryTracker class
// Instructor: Professor Bill Chan 
// December 11, 2026 

#ifndef GROCERY_TRACKER_H
#define GROCERY_TRACKER_H

#include <map>
#include <string>

class GroceryTracker {
public:
	GroceryTracker(const std::string& inputFile, const std::string& backupFile);

	bool LoadItemData();
	bool SaveBackupFile() const;

	int GetItemFrequency(const std::string& itemName) const;
	void PrintFrequencyList() const;
	void PrintHistogram(char symbol = '*') const;

	int GetUniqueItemCount() const;
	int GetTotalPurchases() const;

private:
	std::map<std::string, int> m_itemCounts;
	std::string m_inputFileName;
	std::string m_backupFileName;

	std::string FormatItemName(const std::string& rawName) const;
};

#endif