#include <iostream>
#include <cstdlib>  // For system("clear") or system("cls")
using namespace std;

// Forward declarations of menu functions from role modules
// These functions are defined in their respective .cpp files
void patientMenu();      // Role 1 - Queue
void supplyMenu();       // Role 2 - Stack
void emergencyMenu();    // Role 3 - Priority Queue
void ambulanceMenu();    // Role 4 - Circular Queue

// Function to clear the screen (works on most systems)
void clearScreen() {
    #ifdef _WIN32
        system("cls");  // Windows
    #else
        system("clear");  // Linux/Mac
    #endif
}

// Function to pause and wait for user input
void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// Display the main menu of the hospital system
void displayMainMenu() {
    cout << "\n";
    cout << "========================================\n";
    cout << "  HOSPITAL PATIENT CARE MANAGEMENT     \n";
    cout << "========================================\n";
    cout << "1. Patient Admission Clerk\n";
    cout << "2. Medical Supply Manager\n";
    cout << "3. Emergency Department Officer\n";
    cout << "4. Ambulance Dispatcher\n";
    cout << "0. Exit System\n";
    cout << "========================================\n";
    cout << "Enter your choice: ";
}

// Main program entry point
int main() {
    int choice;
    bool running = true;

    // Main program loop
    while (running) {
        clearScreen();
        displayMainMenu();
        cin >> choice;

        // Input validation
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid input! Please enter a number.\n";
            pauseScreen();
            continue;
        }

        // Route to appropriate module based on user choice
        switch (choice) {
            case 1:
                clearScreen();
                patientMenu();  // Patient Admission Clerk module
                break;

            case 2:
                clearScreen();
                supplyMenu();  // Medical Supply Manager module
                break;

            case 3:
                clearScreen();
                emergencyMenu();  // Emergency Department Officer module
                break;

            case 4:
                clearScreen();
                ambulanceMenu();  // Ambulance Dispatcher module
                break;

            case 0:
                cout << "\nThank you for using the Hospital Management System.\n";
                cout << "Goodbye!\n";
                running = false;
                break;

            default:
                cout << "\nInvalid choice! Please select 1-4 or 0 to exit.\n";
                pauseScreen();
        }
    }

    return 0;
}
