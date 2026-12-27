#include "DataStructures.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

// Global Queue object for managing patients
PatientQueue patientQueue(100);

// File path for CSV data storage
const string PATIENTS_FILE = "patients.csv";

// Helper function to get current date/time as string
static string getCurrentDateTime() {
    time_t now = time(0);
    char buffer[80];
    strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buffer);
}

// Function to load patients from CSV file at program start
void loadPatientsFromFile() {
    ifstream file(PATIENTS_FILE);
    if (!file.is_open()) {
        return;  // File doesn't exist yet, will be created on first save
    }

    string line;
    getline(file, line);  // Skip header line

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Patient patient;

        getline(ss, patient.patientID, ',');
        getline(ss, patient.patientName, ',');
        getline(ss, patient.conditionType, ',');
        getline(ss, patient.admissionDate, ',');

        patientQueue.enqueue(patient);
    }

    file.close();
}

// Function to save all patients to CSV file
void savePatientsToFile() {
    ofstream file(PATIENTS_FILE);
    if (!file.is_open()) {
        cout << "Error: Unable to save to file.\n";
        return;
    }

    // Write header
    file << "PatientID,PatientName,ConditionType,AdmissionDate\n";

    // Write all patients in queue order
    for (int i = 0; i < patientQueue.size(); i++) {
        Patient p = patientQueue.getAt(i);
        file << p.patientID << ","
             << p.patientName << ","
             << p.conditionType << ","
             << p.admissionDate << "\n";
    }

    file.close();
}

// Function 1: Admit Patient (Enqueue)
void admitPatient() {
    cout << "\n=== Admit Patient ===\n";

    if (patientQueue.isFull()) {
        cout << "Error: Patient queue is full! Cannot admit new patients.\n";
        return;
    }

    Patient newPatient;

    cout << "Enter Patient ID (e.g., P001): ";
    cin.ignore();
    getline(cin, newPatient.patientID);

    cout << "Enter Patient Name: ";
    getline(cin, newPatient.patientName);

    cout << "Enter Condition Type (e.g., General, Observation): ";
    getline(cin, newPatient.conditionType);

    newPatient.admissionDate = getCurrentDateTime();

    if (patientQueue.enqueue(newPatient)) {
        cout << "\nPatient admitted successfully!\n";
        cout << "Patient ID: " << newPatient.patientID << "\n";
        cout << "Name: " << newPatient.patientName << "\n";
        cout << "Condition: " << newPatient.conditionType << "\n";
        cout << "Admitted: " << newPatient.admissionDate << "\n";

        savePatientsToFile();  // Save to CSV
    } else {
        cout << "Error: Failed to admit patient!\n";
    }
}

// Function 2: Discharge Patient (Dequeue)
void dischargePatient() {
    cout << "\n=== Discharge Patient ===\n";

    if (patientQueue.isEmpty()) {
        cout << "No patients currently in the queue!\n";
        return;
    }

    Patient dischargedPatient;
    if (patientQueue.dequeue(dischargedPatient)) {
        cout << "\nPatient discharged successfully!\n";
        cout << "Patient ID: " << dischargedPatient.patientID << "\n";
        cout << "Name: " << dischargedPatient.patientName << "\n";
        cout << "Condition: " << dischargedPatient.conditionType << "\n";
        cout << "Admitted: " << dischargedPatient.admissionDate << "\n";

        savePatientsToFile();  // Update CSV
    } else {
        cout << "Error: Failed to discharge patient!\n";
    }
}

// Function 3: View Patient Queue
void viewPatientQueue() {
    cout << "\n=== Current Patient Queue (First-In, First-Out) ===\n";

    if (patientQueue.isEmpty()) {
        cout << "No patients waiting for treatment.\n";
        return;
    }

    cout << "\nTotal patients waiting: " << patientQueue.size() << "\n";
    cout << "\n" << left << setw(5) << "No."
         << setw(15) << "Patient ID"
         << setw(25) << "Patient Name"
         << setw(25) << "Condition Type"
         << setw(20) << "Admission Date" << "\n";
    cout << string(90, '-') << "\n";

    // Display all patients in queue order
    for (int i = 0; i < patientQueue.size(); i++) {
        Patient p = patientQueue.getAt(i);
        cout << left << setw(5) << (i + 1)
             << setw(15) << p.patientID
             << setw(25) << p.patientName
             << setw(25) << p.conditionType
             << setw(20) << p.admissionDate << "\n";
    }
    cout << string(90, '-') << "\n";

    // Show next patient to be discharged
    Patient nextPatient;
    if (patientQueue.peek(nextPatient)) {
        cout << "\nNext patient to be discharged: " << nextPatient.patientName
             << " (" << nextPatient.patientID << ")\n";
    }
}

// Menu function for Patient Admission Clerk
void patientMenu() {
    // Load existing patients from file when entering this module
    static bool firstRun = true;
    if (firstRun) {
        loadPatientsFromFile();
        firstRun = false;
    }

    int choice;
    bool running = true;

    while (running) {
        cout << "\n";
        cout << "========================================\n";
        cout << "      PATIENT ADMISSION CLERK          \n";
        cout << "========================================\n";
        cout << "1. Admit Patient\n";
        cout << "2. Discharge Patient\n";
        cout << "3. View Patient Queue\n";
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
                admitPatient();
                break;

            case 2:
                dischargePatient();
                break;

            case 3:
                viewPatientQueue();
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
