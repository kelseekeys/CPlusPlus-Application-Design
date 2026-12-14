// Name: Kelsee Keys
// Course: CIS 25
// Date: 12/13/2026
// Assignment: Module 8 / Input Validation & Protecting Data

#include <iostream>
#include <string>
#include <limits>

using namespace std;

// Validate student name
string getValidName()
{
    string name;

    while (true)
    {
        cout << "Enter student name: ";
        getline(cin, name);

        if (!name.empty() && name.find_first_not_of(" \t") != string::npos)
        {
            return name;
        }

        cout << "Error: Student name cannot be empty. Try again.\n";
    }
}

// Validate positive student ID
int getValidID()
{
    int id;

    while (true)
    {
        cout << "Enter student ID: ";

        if (cin >> id && id > 0)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return id;
        }

        cout << "Error: ID must be a positive number. Try again.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Validate student grade
double getValidGrade()
{
    double grade;

    while (true)
    {
        cout << "Enter student grade (0-100): ";

        if (cin >> grade && grade >= 0 && grade <= 100)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return grade;
        }

        cout << "Error: Grade must be between 0 and 100. Try again.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Student class
class Student
{
private:
    string name;
    int id;
    double grade;

public:
    Student(string n, int i, double g)
    {
        name = n;
        id = i;
        grade = g;
    }

    void displayStudent()
    {
        cout << "\nStudent Information\n";
        cout << "Name: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Grade: " << grade << endl;
    }
};

int main()
{
    cout << "===== Student Management System =====\n";

    string name = getValidName();
    int id = getValidID();
    double grade = getValidGrade();

    Student student(name, id, grade);

    student.displayStudent();

    cout << "\nStudent successfully added!\n";

    return 0;
}
