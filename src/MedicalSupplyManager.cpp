#include "DataStructures.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

// Global Stack object for managing supplies
SupplyStack supplyStack(100);

// File path for CSV data storage
const string SUPPLY_FILE = "supplies.csv";

// Helper function to get current date/time as string
static string getCurrentDateTime() {
    time_t now = time(0);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buffer);
}

// Function to load supplies from CSV file at program start
void loadSuppliesFromFile() {
    ifstream file(SUPPLY_FILE);
    if (!file.is_open()) {
        return;  // File doesn't exist yet, will be created on first save
    }

    string line;
    getline(file, line);  // Skip header line

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Supply supply;
        string quantityStr;

        getline(ss, supply.type, ',');
        getline(ss, quantityStr, ',');
        getline(ss, supply.batchNumber, ',');
        getline(ss, supply.dateAdded, ',');

        supply.quantity = stoi(quantityStr);
        supplyStack.push(supply);
    }

    file.close();
}

// Function to save all supplies to CSV file
void saveSuppliestoFile() {
    ofstream file(SUPPLY_FILE);
    if (!file.is_open()) {
        cout << "Error: Unable to save to file.\n";
        return;
    }

    // Write header
    file << "Type,Quantity,BatchNumber,DateAdded\n";

    // Write all supplies from bottom to top of stack
    for (int i = 0; i <= supplyStack.getTop(); i++) {
        Supply s = supplyStack.getAt(i);
        file << s.type << ","
             << s.quantity << ","
             << s.batchNumber << ","
             << s.dateAdded << "\n";
    }

    file.close();
}

// Function 1: Add Supply Stock
void addSupplyStock() {
    cout << "\n=== Add Supply Stock ===\n";

    if (supplyStack.isFull()) {
        cout << "Error: Supply storage is full!\n";
        return;
    }

    Supply newSupply;

    cout << "Enter supply type (e.g., Bandages, Syringes, Masks): ";
    cin.ignore();
    getline(cin, newSupply.type);

    cout << "Enter quantity: ";
    cin >> newSupply.quantity;

    if (cin.fail() || newSupply.quantity <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: Invalid quantity!\n";
        return;
    }

    cout << "Enter batch number: ";
    cin.ignore();
    getline(cin, newSupply.batchNumber);

    newSupply.dateAdded = getCurrentDateTime();

    if (supplyStack.push(newSupply)) {
        cout << "\nSupply added successfully!\n";
        cout << "Type: " << newSupply.type << "\n";
        cout << "Quantity: " << newSupply.quantity << "\n";
        cout << "Batch: " << newSupply.batchNumber << "\n";
        cout << "Date Added: " << newSupply.dateAdded << "\n";

        saveSuppliestoFile();  // Save to CSV
    } else {
        cout << "Error: Failed to add supply!\n";
    }
}

// Function 2: Use Last Added Supply (Pop from stack)
void useLastAddedSupply() {
    cout << "\n=== Use Last Added Supply ===\n";

    if (supplyStack.isEmpty()) {
        cout << "No supplies available in storage!\n";
        return;
    }

    Supply usedSupply;
    if (supplyStack.pop(usedSupply)) {
        cout << "\nSupply used successfully!\n";
        cout << "Type: " << usedSupply.type << "\n";
        cout << "Quantity: " << usedSupply.quantity << "\n";
        cout << "Batch: " << usedSupply.batchNumber << "\n";
        cout << "Date Added: " << usedSupply.dateAdded << "\n";

        saveSuppliestoFile();  // Update CSV
    } else {
        cout << "Error: Failed to use supply!\n";
    }
}

// Function 3: View Current Supplies
void viewCurrentSupplies() {
    cout << "\n=== Current Supplies (Most Recent First) ===\n";

    if (supplyStack.isEmpty()) {
        cout << "No supplies in storage.\n";
        return;
    }

    cout << "\nTotal supplies in storage: " << supplyStack.size() << "\n";
    cout << "\n" << left << setw(5) << "No."
         << setw(20) << "Type"
         << setw(12) << "Quantity"
         << setw(15) << "Batch No."
         << setw(20) << "Date Added" << "\n";
    cout << string(72, '-') << "\n";

    // Display from top to bottom (most recent first)
    for (int i = supplyStack.getTop(); i >= 0; i--) {
        Supply s = supplyStack.getAt(i);
        cout << left << setw(5) << (supplyStack.getTop() - i + 1)
             << setw(20) << s.type
             << setw(12) << s.quantity
             << setw(15) << s.batchNumber
             << setw(20) << s.dateAdded << "\n";
    }
    cout << string(72, '-') << "\n";
}

// Menu function for Medical Supply Manager
void supplyMenu() {
    // Load existing supplies from file when entering this module
    static bool firstRun = true;
    if (firstRun) {
        loadSuppliesFromFile();
        firstRun = false;
    }

    int choice;
    bool running = true;

    while (running) {
        cout << "\n";
        cout << "========================================\n";
        cout << "     MEDICAL SUPPLY MANAGER            \n";
        cout << "========================================\n";
        cout << "1. Add Supply Stock\n";
        cout << "2. Use Last Added Supply\n";
        cout << "3. View Current Supplies\n";
        cout << "0. Back to Main Menu\n";
        cout << "========================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid input! Please enter a number.\n";
            cout << "\nPress Enter to continue...";
            cin.get();
            continue;
        }

        switch (choice) {
            case 1:
                addSupplyStock();
                break;

            case 2:
                useLastAddedSupply();
                break;

            case 3:
                viewCurrentSupplies();
                break;

            case 0:
                running = false;
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice! Please select 1-3 or 0.\n";
        }

        if (choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }
}
