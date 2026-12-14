// Name: Kelsee Keys
// Course: CIS 25
// Date: 12/13/2026
// Assignment: Module 14 / C++ & AI Agents

#include <iostream>
#include <string>

using namespace std;

int main() {
    string request;
    int choice;

    cout << "Student Success Assistant\n";
    cout << "How can I help you today?\n";

    cout << "1. Check assignments\n";
    cout << "2. Create a study schedule\n";
    cout << "3. Check grades\n";
    cout << "4. Send a message to an instructor\n";

    cout << "\nEnter your choice: ";
    cin >> choice;

    switch (choice) {

        case 1:
            cout << "Checking upcoming assignments...\n";
            cout << "Assignments organized by due date.\n";
            break;

        case 2:
            cout << "Creating a personalized study schedule...\n";
            cout << "Study schedule created!\n";
            break;

        case 3:
            cout << "Checking grades...\n";
            cout << "Your grades are ready for review.\n";
            break;

        case 4:
            cout << "Preparing a message to your instructor...\n";
            cout << "Human approval is required before sending.\n";
            break;

        default:
            cout << "Invalid selection. Please try again.\n";
    }

    cout << "\nStudent Success Assistant session complete.\n";

    return 0;
}
