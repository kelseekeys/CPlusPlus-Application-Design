#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {

    // 5 records from the Football Players Stats 2026-2027 dataset
    string players[5] = {
        "Brenden Aaronson",
        "Haitam Abaida",
        "James Abankwah",
        "Keyliane Abdallah",
        "Hamza Abdelkarim"
    };

    string teams[5] = {
        "Leeds United",
        "Malaga",
        "Udinese",
        "Marseille",
        "Barcelona"
    };

    string positions[5] = {
        "MF",
        "FW",
        "DF",
        "FW",
        "FW"
    };

    int goals[5] = {
        0,
        0,
        1,
        1,
        0
    };

    // Pointer to the first player's goals
    int *goalPtr = &goals[0];

    // Open a file for writing
    ofstream outFile("football_players.txt");

    if (!outFile) {
        cout << "Error opening file for writing." << endl;
        return 1;
    }

    // Write the player records to the file
    for (int i = 0; i < 5; i++) {
        outFile << players[i] << endl;
        outFile << teams[i] << endl;
        outFile << positions[i] << endl;
        outFile << goals[i] << endl;
    }

    outFile.close();

    cout << "Player records saved to file." << endl;
    cout << endl;

    // Open the file for reading
    ifstream inFile("football_players.txt");

    if (!inFile) {
        cout << "Error opening file for reading." << endl;
        return 1;
    }

    // Display the records read from the file
    cout << "Football Players Stats 2026-2027" << endl;
    cout << "---------------------------------" << endl;

    string player, team, position;
    int playerGoals;

    for (int i = 0; i < 5; i++) {
        getline(inFile, player);
        getline(inFile, team);
        getline(inFile, position);
        inFile >> playerGoals;
        inFile.ignore(1000, '\n');

        cout << "Player: " << player << endl;
        cout << "Team: " << team << endl;
        cout << "Position: " << position << endl;
        cout << "Goals: " << playerGoals << endl;
        cout << endl;
    }

    inFile.close();

    // Access one value through a pointer
    cout << "First player's goals through pointer: "
         << *goalPtr << endl;

    return 0;
}
