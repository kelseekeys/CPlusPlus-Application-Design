// Name: Kelsee Keys
// Course: CIS25
// Date: 12/04/26
// Assignment: Module 12

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

// Student class
class Student
{
private:
    int id;
    string name;
    int pointsEarned;
    int totalPoints;

public:
    // Constructor
    Student(int studentID, string studentName,
            int earned, int possible)
    {
        id = studentID;
        name = studentName;
        pointsEarned = earned;
        totalPoints = possible;
    }

    // Getters
    int getID() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }

    int getPointsEarned() const
    {
        return pointsEarned;
    }

    int getTotalPoints() const
    {
        return totalPoints;
    }

    // Grade calculation
    double calculateScore() const
    {
        if (totalPoints == 0)
            return 0.0;

        return (static_cast<double>(pointsEarned)
                / totalPoints) * 100.0;
    }

    // Display student information
    void display() const
    {
        cout << left << setw(10) << id
             << setw(22) << name
             << setw(15) << pointsEarned
             << setw(15) << totalPoints
             << fixed << setprecision(2)
             << calculateScore() << "%" << endl;
    }
};

// Function to validate integer input
int getValidInteger(string message)
{
    int value;

    while (true)
    {
        cout << message;

        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Please enter a number.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Sort students by ID
void sortStudents(vector<Student>& students)
{
    sort(students.begin(), students.end(),
         [](const Student& a, const Student& b)
         {
             return a.getID() < b.getID();
         });
}

// Check for existing student ID
bool studentExists(const vector<Student>& students, int id)
{
    for (const Student& student : students)
    {
        if (student.getID() == id)
            return true;
    }

    return false;
}

// Add a student
void addStudent(vector<Student>& students)
{
    cout << "\n--- Add New Student ---\n";

    int id = getValidInteger("Enter student ID: ");

    if (studentExists(students, id))
    {
        cout << "That student ID already exists.\n";
        return;
    }

    string name;

    do
    {
        cout << "Enter student name: ";
        getline(cin, name);

        if (name.empty())
            cout << "Name cannot be empty.\n";

    } while (name.empty());

    int earned;
    int possible;

    do
    {
        earned = getValidInteger("Enter points earned: ");
        possible = getValidInteger("Enter total possible points: ");

        if (earned < 0 || possible <= 0 || earned > possible)
        {
            cout << "Invalid points. Please try again.\n";
        }

    } while (earned < 0 || possible <= 0 || earned > possible);

    students.emplace_back(id, name, earned, possible);

    cout << "\nStudent added successfully!\n";
}

// Display all students
void displayStudents(const vector<Student>& students)
{
    if (students.empty())
    {
        cout << "\nNo student records found.\n";
        return;
    }

    cout << "\n--- Student Records ---\n";

    cout << left << setw(10) << "ID"
         << setw(22) << "Name"
         << setw(15) << "Points Earned"
         << setw(15) << "Total Points"
         << "Grade\n";

    cout << string(75, '-') << endl;

    for (const Student& student : students)
    {
        student.display();
    }
}

// Binary search for a student by ID
int binarySearch(const vector<Student>& students, int targetID)
{
    int first = 0;
    int last = static_cast<int>(students.size()) - 1;

    while (first <= last)
    {
        int middle = first + (last - first) / 2;

        if (students[middle].getID() == targetID)
        {
            return middle;
        }
        else if (students[middle].getID() < targetID)
        {
            first = middle + 1;
        }
        else
        {
            last = middle - 1;
        }
    }

    return -1;
}

// Search for a student
void searchStudent(vector<Student>& students)
{
    if (students.empty())
    {
        cout << "\nNo student records available to search.\n";
        return;
    }

    // Binary search requires sorted records
    sortStudents(students);

    int id = getValidInteger("\nEnter student ID to search: ");

    int result = binarySearch(students, id);

    if (result != -1)
    {
        cout << "\nStudent found!\n";

        cout << left << setw(10) << "ID"
             << setw(22) << "Name"
             << setw(15) << "Points Earned"
             << setw(15) << "Total Points"
             << "Grade\n";

        students[result].display();
    }
    else
    {
        cout << "\nStudent not found.\n";
    }
}

// Save student records to a file
void saveStudents(const vector<Student>& students)
{
    ofstream outFile("students.txt");

    if (!outFile)
    {
        cout << "Error saving student records.\n";
        return;
    }

    for (const Student& student : students)
    {
        outFile << student.getID() << "|"
                << student.getName() << "|"
                << student.getPointsEarned() << "|"
                << student.getTotalPoints() << endl;
    }

    outFile.close();

    cout << "\nStudent records saved successfully!\n";
}

// Load student records from a file
void loadStudents(vector<Student>& students)
{
    ifstream inFile("students.txt");

    if (!inFile)
    {
        cout << "No existing student file found. Starting fresh.\n";
        return;
    }

    string line;

    while (getline(inFile, line))
    {
        size_t first = line.find('|');
        size_t second = line.find('|', first + 1);
        size_t third = line.find('|', second + 1);

        if (first == string::npos ||
            second == string::npos ||
            third == string::npos)
        {
            continue;
        }

        try
        {
            int id = stoi(line.substr(0, first));

            string name = line.substr(
                first + 1, second - first - 1);

            int earned = stoi(line.substr(
                second + 1, third - second - 1));

            int possible = stoi(line.substr(third + 1));

            if (name.empty() || possible <= 0 ||
                earned < 0 || earned > possible ||
                studentExists(students, id))
            {
                continue;
            }

            students.emplace_back(id, name, earned, possible);
        }
        catch (...)
        {
            // Skip invalid records
            continue;
        }
    }

    inFile.close();

    cout << "\nStudent records loaded successfully!\n";
}

// Main program
int main()
{
    vector<Student> students;

    // Load saved records when program starts
    loadStudents(students);

    int choice;

    do
    {
        cout << "\n=================================\n";
        cout << "     STUDENT MANAGEMENT SYSTEM\n";
        cout << "=================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student by ID\n";
        cout << "4. Sort Students by ID\n";
        cout << "5. Save Student Records\n";
        cout << "6. Calculate Student Grade\n";
        cout << "7. Exit\n";
        cout << "=================================\n";

        choice = getValidInteger("Enter your choice: ");

        switch (choice)
        {
            case 1:
                addStudent(students);
                break;

            case 2:
                displayStudents(students);
                break;

            case 3:
                searchStudent(students);
                break;

            case 4:
                sortStudents(students);
                cout << "\nStudents sorted by ID successfully\n";
                break;

            case 5:
                saveStudents(students);
                break;

            case 6:
                displayStudents(students);
                break;

            case 7:
                saveStudents(students);
                cout << "\nThank you for using the Student Management System!\n";
                break;

            default:
                cout << "\nInvalid menu choice. Please try again.\n";
        }

    } while (choice != 7);

    return 0;
}
