#include "DataStructures.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

// Global Circular Queue object for managing ambulances
AmbulanceCircularQueue ambulanceQueue(10);

// File path for CSV data storage
const string AMBULANCE_FILE = "ambulances.csv";

// Function to load ambulances from CSV file at program start
void loadAmbulancesFromFile() {
    ifstream file(AMBULANCE_FILE);
    if (!file.is_open()) {
        return;  // File doesn't exist yet, will be created on first save
    }

    string line;
    getline(file, line);  // Skip header line

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Ambulance ambulance;

        getline(ss, ambulance.ambulanceID, ',');
        getline(ss, ambulance.driverName, ',');
        getline(ss, ambulance.status, ',');

        ambulanceQueue.enqueue(ambulance);
    }

    file.close();
}

// Function to save all ambulances to CSV file
void saveAmbulancesToFile() {
    ofstream file(AMBULANCE_FILE);
    if (!file.is_open()) {
        cout << "Error: Unable to save to file.\n";
        return;
    }

    // Write header
    file << "AmbulanceID,DriverName,Status\n";

    // Write all ambulances in circular queue order
    for (int i = 0; i < ambulanceQueue.size(); i++) {
        Ambulance a = ambulanceQueue.getAt(i);
        file << a.ambulanceID << ","
             << a.driverName << ","
             << a.status << "\n";
    }

    file.close();
}

// Helper function to update ambulance status in queue
bool updateAmbulanceStatus(string ambulanceID, string newStatus) {
    // Temporary storage to rebuild queue
    Ambulance temp[10];
    int count = ambulanceQueue.size();
    bool found = false;

    // Extract all ambulances and update the matching one
    for (int i = 0; i < count; i++) {
        temp[i] = ambulanceQueue.getAt(i);
        if (temp[i].ambulanceID == ambulanceID) {
            temp[i].status = newStatus;
            found = true;
        }
    }

    if (!found) return false;

    // Clear and rebuild queue with updated data
    while (!ambulanceQueue.isEmpty()) {
        Ambulance dummy;
        ambulanceQueue.dequeue(dummy);
    }

    for (int i = 0; i < count; i++) {
        ambulanceQueue.enqueue(temp[i]);
    }

    return true;
}

// Helper function to remove ambulance from queue
bool removeAmbulance(string ambulanceID) {
    // Temporary storage to rebuild queue
    Ambulance temp[10];
    int count = ambulanceQueue.size();
    bool found = false;
    int newCount = 0;

    // Extract all ambulances except the one to remove
    for (int i = 0; i < count; i++) {
        Ambulance current = ambulanceQueue.getAt(i);
        if (current.ambulanceID == ambulanceID) {
            found = true;  // Skip this ambulance
        } else {
            temp[newCount++] = current;  // Keep this ambulance
        }
    }

    if (!found) return false;

    // Clear queue
    while (!ambulanceQueue.isEmpty()) {
        Ambulance dummy;
        ambulanceQueue.dequeue(dummy);
    }

    // Rebuild queue without the removed ambulance
    for (int i = 0; i < newCount; i++) {
        ambulanceQueue.enqueue(temp[i]);
    }

    return true;
}

// Function 1: Register Ambulance
void registerAmbulance() {
    cout << "\n=== Register Ambulance ===\n";

    if (ambulanceQueue.isFull()) {
        cout << "Error: Ambulance queue is full!\n";
        return;
    }

    Ambulance newAmbulance;

    cout << "Enter ambulance ID (e.g., AMB001, AMB002): ";
    cin.ignore();
    getline(cin, newAmbulance.ambulanceID);

    cout << "Enter driver name: ";
    getline(cin, newAmbulance.driverName);

    newAmbulance.status = "Available";

    if (ambulanceQueue.enqueue(newAmbulance)) {
        cout << "\nAmbulance registered successfully!\n";
        cout << "Ambulance ID: " << newAmbulance.ambulanceID << "\n";
        cout << "Driver: " << newAmbulance.driverName << "\n";
        cout << "Status: " << newAmbulance.status << "\n";

        saveAmbulancesToFile();  // Save to CSV
    } else {
        cout << "Error: Failed to register ambulance!\n";
    }
}

// Function 2: Rotate Ambulance Shift
void rotateAmbulanceShift() {
    cout << "\n=== Rotate Ambulance Shift ===\n";

    if (ambulanceQueue.isEmpty()) {
        cout << "No ambulances in the rotation schedule!\n";
        return;
    }

    Ambulance frontAmbulance;
    ambulanceQueue.peek(frontAmbulance);

    cout << "Current front ambulance: " << frontAmbulance.ambulanceID
         << " (Driver: " << frontAmbulance.driverName << ")\n";

    if (ambulanceQueue.rotate()) {
        Ambulance newFront;
        ambulanceQueue.peek(newFront);

        cout << "\nShift rotated successfully!\n";
        cout << "Previous ambulance " << frontAmbulance.ambulanceID
             << " moved to end of rotation.\n";
        cout << "New front ambulance: " << newFront.ambulanceID
             << " (Driver: " << newFront.driverName << ")\n";

        saveAmbulancesToFile();  // Update CSV
    } else {
        cout << "Error: Failed to rotate shift!\n";
    }
}

// Function 3: Display Ambulance Schedule
void displayAmbulanceSchedule() {
    cout << "\n=== Ambulance Schedule (Rotation Order) ===\n";

    if (ambulanceQueue.isEmpty()) {
        cout << "No ambulances in rotation schedule.\n";
        return;
    }

    cout << "\nTotal ambulances on duty: " << ambulanceQueue.size() << "\n";
    cout << "\n" << left << setw(10) << "Position"
         << setw(15) << "Ambulance ID"
         << setw(25) << "Driver Name"
         << setw(15) << "Status" << "\n";
    cout << string(65, '-') << "\n";

    // Display all ambulances in rotation order
    for (int i = 0; i < ambulanceQueue.size(); i++) {
        Ambulance a = ambulanceQueue.getAt(i);
        string position = (i == 0) ? "NEXT" : to_string(i + 1);

        cout << left << setw(10) << position
             << setw(15) << a.ambulanceID
             << setw(25) << a.driverName
             << setw(15) << a.status << "\n";
    }
    cout << string(65, '-') << "\n";

    // Show next ambulance for duty
    Ambulance nextAmbulance;
    if (ambulanceQueue.peek(nextAmbulance)) {
        cout << "\nNext ambulance for duty: " << nextAmbulance.ambulanceID
             << " (Driver: " << nextAmbulance.driverName << ")\n";
    }
}

// Function 4: Update Ambulance Status
void updateAmbulanceStatusMenu() {
    cout << "\n=== Update Ambulance Status ===\n";

    if (ambulanceQueue.isEmpty()) {
        cout << "No ambulances registered!\n";
        return;
    }

    // Display current ambulances
    cout << "\nCurrent Ambulances:\n";
    for (int i = 0; i < ambulanceQueue.size(); i++) {
        Ambulance a = ambulanceQueue.getAt(i);
        cout << (i + 1) << ". " << a.ambulanceID
             << " - " << a.driverName
             << " [" << a.status << "]\n";
    }

    string ambulanceID;
    cout << "\nEnter Ambulance ID to update: ";
    cin.ignore();
    getline(cin, ambulanceID);

    int statusChoice;
    cout << "\nSelect new status:\n";
    cout << "1. Available\n";
    cout << "2. On Duty\n";
    cout << "Enter choice: ";
    cin >> statusChoice;

    if (cin.fail() || (statusChoice != 1 && statusChoice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: Invalid choice!\n";
        return;
    }

    string newStatus = (statusChoice == 1) ? "Available" : "On Duty";

    if (updateAmbulanceStatus(ambulanceID, newStatus)) {
        cout << "\nStatus updated successfully!\n";
        cout << "Ambulance " << ambulanceID << " is now: " << newStatus << "\n";
        saveAmbulancesToFile();
    } else {
        cout << "\nError: Ambulance ID not found!\n";
    }
}

// Function 5: Unregister Ambulance
void unregisterAmbulance() {
    cout << "\n=== Unregister Ambulance ===\n";

    if (ambulanceQueue.isEmpty()) {
        cout << "No ambulances registered!\n";
        return;
    }

    // Display current ambulances
    cout << "\nCurrent Ambulances:\n";
    for (int i = 0; i < ambulanceQueue.size(); i++) {
        Ambulance a = ambulanceQueue.getAt(i);
        cout << (i + 1) << ". " << a.ambulanceID
             << " - " << a.driverName
             << " [" << a.status << "]\n";
    }

    string ambulanceID;
    cout << "\nEnter Ambulance ID to unregister: ";
    cin.ignore();
    getline(cin, ambulanceID);

    // Confirmation
    char confirm;
    cout << "Are you sure you want to unregister " << ambulanceID << "? (y/n): ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        if (removeAmbulance(ambulanceID)) {
            cout << "\nAmbulance " << ambulanceID << " unregistered successfully!\n";
            saveAmbulancesToFile();
        } else {
            cout << "\nError: Ambulance ID not found!\n";
        }
    } else {
        cout << "\nUnregister cancelled.\n";
    }
}

// Menu function for Ambulance Dispatcher
void ambulanceMenu() {
    // Load existing ambulances from file when entering this module
    static bool firstRun = true;
    if (firstRun) {
        loadAmbulancesFromFile();
        firstRun = false;
    }

    int choice;
    bool running = true;

    while (running) {
        cout << "\n";
        cout << "========================================\n";
        cout << "       AMBULANCE DISPATCHER            \n";
        cout << "========================================\n";
        cout << "1. Register Ambulance\n";
        cout << "2. Rotate Ambulance Shift\n";
        cout << "3. Display Ambulance Schedule\n";
        cout << "4. Update Ambulance Status\n";
        cout << "5. Unregister Ambulance\n";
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
                registerAmbulance();
                break;

            case 2:
                rotateAmbulanceShift();
                break;

            case 3:
                displayAmbulanceSchedule();
                break;

            case 4:
                updateAmbulanceStatusMenu();
                break;

            case 5:
                unregisterAmbulance();
                break;

            case 0:
                running = false;
                cout << "\nReturning to Main Menu...\n";
                break;

            default:
                cout << "\nInvalid choice! Please select 1-5 or 0.\n";
        }

        if (choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }
}
