// Name: Kelsee Keys
// Course: CIS25
// Date: 12/07/26
// Assignment: Module 10

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>
#include <cmath>

using namespace std;

// =========================================
// INPUT VALIDATION FUNCTIONS
// =========================================

int getInt(string message)
{
    string input;
    int number;
    char extra;

    while (true) {
        cout << message;
        getline(cin, input);

        stringstream ss(input);

        if (ss >> number && !(ss >> extra)) {
            return number;
        }

        cout << "Invalid input. Please enter a whole number.\n";
    }
}

double getDouble(string message) {
    string input;
    double number;
    char extra;

    while (true) {
        cout << message;
        getline(cin, input);

        stringstream ss(input);

        if (ss >> number && !(ss >> extra) && isfinite(number)) {
            return number;
        }

        cout << "Invalid input. Please enter a valid number.\n";
    }
}

string getText(string message) {
    string input;

    while (true) {
        cout << message;
        getline(cin, input);

        if (!input.empty()) {
            return input;
        }

        cout << "Input cannot be empty.\n";
    }
}

// ==========================================
// STUDENT CLASS
// ==========================================

class Student {
public:
    int id;
    string name;
    string major;
    double grade;

    Student() {
        id = 0;
        name = "";
        major = "";
        grade = 0.0;
    }

    void display() {
        cout << left << setw(10) << id
             << setw(22) << name
             << setw(25) << major
             << fixed << setprecision(2)
             << grade << endl;
    }
};

// ==========================================
// STUDENT MANAGER CLASS
// ==========================================

class StudentManager {

private:

    Student* students;
    int count;
    int capacity;

    // Expand dynamic array
    void expandArray() {

        capacity *= 2;

        Student* newStudents = new Student[capacity];

        for (int i = 0; i < count; i++) {
            newStudents[i] = students[i];
        }

        delete[] students;

        students = newStudents;
    }

    // Sort students by ID
    void sortStudents() {

        for (int i = 0; i < count - 1; i++) {

            for (int j = 0; j < count - i - 1; j++) {

                if (students[j].id > students[j + 1].id) {

                    Student temp = students[j];

                    students[j] = students[j + 1];

                    students[j + 1] = temp;
                }
            }
        }
    }

    // Binary search
    int binarySearch(int target) {

        int low = 0;
        int high = count - 1;

        while (low <= high) {

            int mid = low + (high - low) / 2;

            if (students[mid].id == target) {
                return mid;
            }

            if (students[mid].id < target) {
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }

        return -1;
    }

public:

    // Constructor
    StudentManager() {

        count = 0;
        capacity = 5;

        students = new Student[capacity];

        loadFromFile();
    }

    // Destructor
    ~StudentManager() {

        saveToFile();

        delete[] students;
    }

    // =====================================
    // FILE HANDLING
    // =====================================

    void loadFromFile() {

        ifstream file("students.txt");

        if (!file) {
            cout << "\nNo existing records found.\n";
            return;
        }

        Student s;

        while (file >> s.id
                    >> quoted(s.name)
                    >> quoted(s.major)
                    >> s.grade) {

            if (s.id <= 0 || s.name.empty() ||
                s.major.empty() || !isfinite(s.grade) ||
                s.grade < 0 || s.grade > 100) {
                continue;
            }

            if (binarySearch(s.id) != -1) {
                continue;
            }

            if (count == capacity) {
                expandArray();
            }

            students[count++] = s;
        }

        file.close();

        sortStudents();

        cout << "Student records loaded successfully!\n";
    }

    void saveToFile() {

        ofstream file("students.txt");

        if (!file) {
            cout << "Error saving student records.\n";
            return;
        }

        for (int i = 0; i < count; i++) {

            file << students[i].id << " "
                 << quoted(students[i].name) << " "
                 << quoted(students[i].major) << " "
                 << students[i].grade << endl;
        }

        file.close();
    }

    // =====================================
    // ADD STUDENT
    // =====================================

    void addStudent() {

        if (count == capacity) {
            expandArray();
        }

        Student s;

        s.id = getInt("Enter Student ID: ");

        if (s.id <= 0) {
            cout << "Student ID must be positive.\n";
            return;
        }

        if (binarySearch(s.id) != -1) {
            cout << "Student ID already exists.\n";
            return;
        }

        s.name = getText("Enter Student Name: ");

        s.major = getText("Enter Major: ");

        s.grade = getDouble("Enter Grade (0-100): ");

        if (s.grade < 0 || s.grade > 100) {
            cout << "Invalid grade. Grade must be 0-100.\n";
            return;
        }

        students[count++] = s;

        sortStudents();

        saveToFile();

        cout << "\nStudent added successfully!\n";
    }

    // =====================================
    // VIEW STUDENTS
    // =====================================

    void viewStudents() {

        if (count == 0) {
            cout << "\nNo student records found.\n";
            return;
        }

        cout << "\n";
        cout << "================ STUDENT RECORDS ================\n";

        cout << left << setw(10) << "ID"
             << setw(22) << "NAME"
             << setw(25) << "MAJOR"
             << "GRADE\n";

        cout << "--------------------------------------------------\n";

        for (int i = 0; i < count; i++) {
            students[i].display();
        }

        cout << "==================================================\n";
    }

    // ======================================
    // SEARCH STUDENT BY ID
    // ======================================

    void searchStudent() {

        int id = getInt("Enter Student ID to search: ");

        int result = binarySearch(id);

        if (result != -1) {

            cout << "\nStudent Found:\n";

            students[result].display();
        }
        else {

            cout << "\nStudent not found.\n";
        }
    }

    // ======================================
    // UPDATE STUDENT
    // ======================================

    void updateStudent() {

        int id = getInt("Enter Student ID to update: ");

        int index = binarySearch(id);

        if (index == -1) {

            cout << "Student not found.\n";
            return;
        }

        cout << "\nEnter new student information:\n";

        students[index].name = getText("New Name: ");

        students[index].major = getText("New Major: ");

        double grade = getDouble("New Grade (0-100): ");

        if (grade < 0 || grade > 100) {

            cout << "Invalid grade.\n";
            return;
        }

        students[index].grade = grade;

        saveToFile();

        cout << "Student updated successfully!\n";
    }

    // ======================================
    // DELETE STUDENT
    // ======================================

    void deleteStudent() {

        int id = getInt("Enter Student ID to delete: ");

        int index = binarySearch(id);

        if (index == -1) {

            cout << "Student not found.\n";
            return;
        }

        for (int i = index; i < count - 1; i++) {

            students[i] = students[i + 1];
        }

        count--;

        saveToFile();

        cout << "Student deleted successfully.\n";
    }

    // ======================================
    // STUDENT STATISTICS
    // ======================================

    void statistics() {

        if (count == 0) {

            cout << "No records available.\n";
            return;
        }

        double total = 0;

        double highest = students[0].grade;

        double lowest = students[0].grade;

        for (int i = 0; i < count; i++) {

            total += students[i].grade;

            if (students[i].grade > highest) {
                highest = students[i].grade;
            }

            if (students[i].grade < lowest) {
                lowest = students[i].grade;
            }
        }

        cout << "\n========= STUDENT STATISTICS =========\n";

        cout << "Total Students: " << count << endl;

        cout << "Average Grade: " << total / count << endl;

        cout << "Highest Grade: " << highest << endl;

        cout << "Lowest Grade: " << lowest << endl;
    }

    // ======================================
    // DATA TYPES AND POINTERS
    // ======================================

    void showDataInfo() {

        cout << "\n========= DATA TYPE SIZES =========\n";

        cout << "Integer: " << sizeof(int) << " bytes\n";

        cout << "Double: " << sizeof(double) << " bytes\n";

        cout << "Character: " << sizeof(char) << " bytes\n";

        cout << "Boolean: " << sizeof(bool) << " bytes\n";

        cout << "Student Object: " << sizeof(Student) << " bytes\n";

        cout << "Student Pointer: " << sizeof(Student*) << " bytes\n";

        if (count > 0) {

            Student* ptr = students;

            cout << "\n========= POINTER DEMONSTRATION =========\n";

            cout << "First Student ID: " << ptr->id << endl;

            cout << "First Student Name: " << ptr->name << endl;
        }
    }

    // ======================================
    // FUTURE AI FEATURE 1
    // PERFORMANCE ANALYSIS
    // ======================================

    void aiPerformanceAnalysis() {

        cout << "\n===== STUDENT PERFORMANCE ANALYSIS =====\n";

        if (count == 0) {

            cout << "No student records available.\n";
            return;
        }

        for (int i = 0; i < count; i++) {

            cout << "\nStudent: " << students[i].name;

            cout << "\nGrade: " << students[i].grade;

            if (students[i].grade < 70) {

                cout << "\nRecommendation: Additional academic support suggested.";
            }

            else if (students[i].grade < 85) {

                cout << "\nRecommendation: Continue monitoring progress.";
            }

            else {

                cout << "\nRecommendation: Student is performing well.";
            }

            cout << "\n";
        }

        cout << "\nAnalysis complete!\n";
    }

    // ======================================
    // FUTURE AI FEATURE 2
    // AUTOMATED DATA VALIDATION
    // ======================================

    void aiDataValidation() {

        cout << "\n===== AUTOMATED DATA VALIDATION =====\n";

        int issues = 0;

        for (int i = 0; i < count; i++) {

            if (students[i].id <= 0) {

                cout << "Invalid student ID found.\n";
                issues++;
            }

            if (students[i].name.empty()) {

                cout << "Missing student name.\n";
                issues++;
            }

            if (students[i].major.empty()) {

                cout << "Missing student major.\n";
                issues++;
            }

            if (students[i].grade < 0 ||
                students[i].grade > 100) {

                cout << "Invalid grade for student ID: "
                     << students[i].id << endl;

                issues++;
            }
        }

        if (issues == 0) {

            cout << "All student records passed validation!\n";
        }
        else {

            cout << "Total issues found: " << issues << endl;
        }
    }

    // ======================================
    // FUTURE AI FEATURE 3
    // SMART SEARCH BY NAME
    // ======================================

    void aiSmartSearch() {

        string searchName;

        bool found = false;

        cout << "\n===== SMART STUDENT SEARCH =====\n";

        cout << "Enter student name to search: ";

        getline(cin, searchName);

        if (searchName.empty()) {

            cout << "Search cannot be empty.\n";
            return;
        }

        // Convert search text to lowercase
        transform(searchName.begin(), searchName.end(),
                  searchName.begin(),
                  [](unsigned char c) {
                      return static_cast<char>(tolower(c));
                  });

        for (int i = 0; i < count; i++) {

            string studentName = students[i].name;

            transform(studentName.begin(), studentName.end(),
                      studentName.begin(),
                      [](unsigned char c) {
                          return static_cast<char>(tolower(c));
                      });

            if (studentName.find(searchName) != string::npos) {

                students[i].display();

                found = true;
            }
        }

        if (!found) {

            cout << "No matching students found.\n";
        }
    }

    // ======================================
    // FUTURE AI MENU
    // ======================================

    void futureAIMenu() {

        int choice;

        do {

            cout << "\n====================================\n";
            cout << "          FUTURE AI FEATURES\n";
            cout << "====================================\n";

            cout << "1. Student Performance Analysis\n";
            cout << "2. Automated Data Validation\n";
            cout << "3. Smart Student Search\n";
            cout << "4. Return to Main Menu\n";

            cout << "====================================\n";

            choice = getInt("Enter choice: ");

            switch (choice) {

                case 1:
                    aiPerformanceAnalysis();
                    break;

                case 2:
                    aiDataValidation();
                    break;

                case 3:
                    aiSmartSearch();
                    break;

                case 4:
                    cout << "Returning to main menu...\n";
                    break;

                default:
                    cout << "Invalid choice!\n";
            }

        } while (choice != 4);
    }

};

// ==========================================
// MAIN PROGRAM
// ==========================================

int main() {

    StudentManager manager;

    int role;

    cout << "\n";
    cout << "========================================\n";
    cout << "     STUDENT RECORD MANAGEMENT SYSTEM\n";
    cout << "========================================\n";

    cout << "\nSelect User Role:\n";

    cout << "1. Admin\n";
    cout << "2. Regular User\n";
    cout << "3. Exit\n";

    role = getInt("Enter choice: ");

    if (role == 3) {

        cout << "Goodbye!\n";
        return 0;
    }

    if (role != 1 && role != 2) {

        cout << "Invalid role selection!\n";
        return 0;
    }

    bool isAdmin = (role == 1);

    cout << "\nWelcome ";

    if (isAdmin) {
        cout << "Admin!\n";
    }
    else {
        cout << "Regular User!\n";
    }

    int choice;

    do {

        cout << "\n====================================\n";
        cout << "             MAIN MENU\n";
        cout << "====================================\n";

        if (isAdmin) {

            cout << "1. Add Student\n";
            cout << "2. View Students\n";
            cout << "3. Search Student\n";
            cout << "4. Update Student\n";
            cout << "5. Delete Student\n";
            cout << "6. Student Statistics\n";
            cout << "7. Data Type Sizes and Pointers\n";
            cout << "8. Future AI Features\n";
            cout << "9. Save and Exit\n";
        }

        else {

            cout << "1. View Students\n";
            cout << "2. Search Student\n";
            cout << "3. Student Statistics\n";
            cout << "4. Data Type Sizes and Pointers\n";
            cout << "5. Exit\n";
        }

        cout << "====================================\n";

        choice = getInt("Enter choice: ");

        if (isAdmin) {

            switch (choice) {

                case 1:
                    manager.addStudent();
                    break;

                case 2:
                    manager.viewStudents();
                    break;

                case 3:
                    manager.searchStudent();
                    break;

                case 4:
                    manager.updateStudent();
                    break;

                case 5:
                    manager.deleteStudent();
                    break;

                case 6:
                    manager.statistics();
                    break;

                case 7:
                    manager.showDataInfo();
                    break;

                case 8:
                    manager.futureAIMenu();
                    break;

                case 9:
                    manager.saveToFile();
                    cout << "Records saved. Goodbye!\n";
                    break;

                default:
                    cout << "Invalid choice.\n";
            }
        }

        else {

            switch (choice) {

                case 1:
                    manager.viewStudents();
                    break;

                case 2:
                    manager.searchStudent();
                    break;

                case 3:
                    manager.statistics();
                    break;

                case 4:
                    manager.showDataInfo();
                    break;

                case 5:
                    cout << "Goodbye!\n";
                    break;

                default:
                    cout << "Invalid choice.\n";
            }
        }

    } while ((isAdmin && choice != 9) ||
             (!isAdmin && choice != 5));

    return 0;
}
