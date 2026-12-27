#include "DataStructures.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

// Global Priority Queue object for managing emergency cases
EmergencyPriorityQueue emergencyQueue(100);

// File path for CSV data storage
const string EMERGENCY_FILE = "emergencies.csv";

// Helper function to get current date/time as string
static string getCurrentDateTime() {
    time_t now = time(0);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buffer);
}

// Helper function to get priority level description
string getPriorityDescription(int level) {
    switch(level) {
        case 1: return "Critical";
        case 2: return "Urgent";
        case 3: return "Non-urgent";
        default: return "Unknown";
    }
}

// Function to load emergencies from CSV file at program start
void loadEmergenciesFromFile() {
    ifstream file(EMERGENCY_FILE);
    if (!file.is_open()) {
        return;  // File doesn't exist yet, will be created on first save
    }

    string line;
    getline(file, line);  // Skip header line

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Emergency emergency;
        string priorityStr;

        getline(ss, emergency.patientName, ',');
        getline(ss, emergency.emergencyType, ',');
        getline(ss, priorityStr, ',');
        getline(ss, emergency.timestamp, ',');

        emergency.priorityLevel = stoi(priorityStr);
        emergencyQueue.enqueue(emergency);
    }

    file.close();
}

// Function to save all emergencies to CSV file
void saveEmergenciesToFile() {
    ofstream file(EMERGENCY_FILE);
    if (!file.is_open()) {
        cout << "Error: Unable to save to file.\n";
        return;
    }

    // Write header
    file << "PatientName,EmergencyType,PriorityLevel,Timestamp\n";

    // Write all emergencies
    for (int i = 0; i <= emergencyQueue.getRear(); i++) {
        Emergency e = emergencyQueue.getAt(i);
        file << e.patientName << ","
             << e.emergencyType << ","
             << e.priorityLevel << ","
             << e.timestamp << "\n";
    }

    file.close();
}

// Function 1: Log Emergency Case
void logEmergencyCase() {
    cout << "\n=== Log Emergency Case ===\n";

    if (emergencyQueue.isFull()) {
        cout << "Error: Emergency queue is full!\n";
        return;
    }

    Emergency newCase;

    cout << "Enter patient name: ";
    cin.ignore();
    getline(cin, newCase.patientName);

    cout << "Enter emergency type (e.g., Cardiac Arrest, Fracture, Minor Cut): ";
    getline(cin, newCase.emergencyType);

    cout << "\nPriority Levels:\n";
    cout << "1 - Critical (Life-threatening)\n";
    cout << "2 - Urgent (Serious but stable)\n";
    cout << "3 - Non-urgent (Minor injury)\n";
    cout << "Enter priority level (1-3): ";
    cin >> newCase.priorityLevel;

    if (cin.fail() || newCase.priorityLevel < 1 || newCase.priorityLevel > 3) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: Invalid priority level!\n";
        return;
    }

    newCase.timestamp = getCurrentDateTime();

    if (emergencyQueue.enqueue(newCase)) {
        cout << "\nEmergency case logged successfully!\n";
        cout << "Patient: " << newCase.patientName << "\n";
        cout << "Emergency Type: " << newCase.emergencyType << "\n";
        cout << "Priority: " << getPriorityDescription(newCase.priorityLevel) << "\n";
        cout << "Timestamp: " << newCase.timestamp << "\n";

        saveEmergenciesToFile();  // Save to CSV
    } else {
        cout << "Error: Failed to log emergency case!\n";
    }
}

// Function 2: Process Most Critical Case
void processMostCriticalCase() {
    cout << "\n=== Process Most Critical Case ===\n";

    if (emergencyQueue.isEmpty()) {
        cout << "No emergency cases pending!\n";
        return;
    }

    Emergency criticalCase;
    if (emergencyQueue.dequeue(criticalCase)) {
        cout << "\nProcessing emergency case:\n";
        cout << "Patient: " << criticalCase.patientName << "\n";
        cout << "Emergency Type: " << criticalCase.emergencyType << "\n";
        cout << "Priority: " << getPriorityDescription(criticalCase.priorityLevel) << "\n";
        cout << "Timestamp: " << criticalCase.timestamp << "\n";
        cout << "\nCase has been attended.\n";

        saveEmergenciesToFile();  // Update CSV
    } else {
        cout << "Error: Failed to process case!\n";
    }
}

// Function 3: View Pending Emergency Cases
void viewPendingEmergencyCases() {
    cout << "\n=== Pending Emergency Cases (By Priority) ===\n";

    if (emergencyQueue.isEmpty()) {
        cout << "No emergency cases pending.\n";
        return;
    }

    cout << "\nTotal pending cases: " << emergencyQueue.size() << "\n";
    cout << "\n" << left << setw(5) << "No."
         << setw(25) << "Patient Name"
         << setw(20) << "Emergency Type"
         << setw(15) << "Priority"
         << setw(20) << "Timestamp" << "\n";
    cout << string(85, '-') << "\n";

    // Display all cases in priority order
    for (int i = 0; i <= emergencyQueue.getRear(); i++) {
        Emergency e = emergencyQueue.getAt(i);
        cout << left << setw(5) << (i + 1)
             << setw(25) << e.patientName
             << setw(20) << e.emergencyType
             << setw(15) << getPriorityDescription(e.priorityLevel)
             << setw(20) << e.timestamp << "\n";
    }
    cout << string(85, '-') << "\n";

    // Show next case to be processed
    Emergency nextCase;
    if (emergencyQueue.peek(nextCase)) {
        cout << "\nNext case to process: " << nextCase.patientName
             << " (" << getPriorityDescription(nextCase.priorityLevel) << ")\n";
    }
}

// Menu function for Emergency Department Officer
void emergencyMenu() {
    // Load existing emergencies from file when entering this module
    static bool firstRun = true;
    if (firstRun) {
        loadEmergenciesFromFile();
        firstRun = false;
    }

    int choice;
    bool running = true;

    while (running) {
        cout << "\n";
        cout << "========================================\n";
        cout << "   EMERGENCY DEPARTMENT OFFICER        \n";
        cout << "========================================\n";
        cout << "1. Log Emergency Case\n";
        cout << "2. Process Most Critical Case\n";
        cout << "3. View Pending Emergency Cases\n";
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
                logEmergencyCase();
                break;

            case 2:
                processMostCriticalCase();
                break;

            case 3:
                viewPendingEmergencyCases();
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
