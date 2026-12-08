// Name: Kelsee Keys
// Course: CIS25
// Date: 12/06/26
// Assignment: Module 13

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Student Info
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
             << setw(20) << name
             << setw(20) << major
             << fixed << setprecision(2) << grade << endl;
    }
};

// Student Admin
class StudentManager {
private:
    Student* students;
    int count;
    int capacity;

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

    int binarySearch(int target) {
        int low = 0;
        int high = count - 1;

        while (low <= high) {
            int mid = low + (high - low) / 2;

            if (students[mid].id == target)
                return mid;

            if (students[mid].id < target)
                low = mid + 1;
            else
                high = mid - 1;
        }

        return -1;
    }

    void expandArray() {
        capacity *= 2;
        Student* newStudents = new Student[capacity];

        for (int i = 0; i < count; i++) {
            newStudents[i] = students[i];
        }

        delete[] students;
        students = newStudents;
    }

public:
    StudentManager() {
        count = 0;
        capacity = 5;
        students = new Student[capacity];
        loadFromFile();
    }

    ~StudentManager() {
        saveToFile();
        delete[] students;
    }

    // Load records from file
    void loadFromFile() {
        ifstream file("students.txt");

        if (!file) return;

        Student s;

        while (file >> s.id
                    >> quoted(s.name)
                    >> quoted(s.major)
                    >> s.grade) {

            if (count == capacity)
                expandArray();

            students[count++] = s;
        }

        file.close();
        sortStudents();
    }

    // Save records to file
    void saveToFile() {
        ofstream file("students.txt");

        for (int i = 0; i < count; i++) {
            file << students[i].id << " "
                 << quoted(students[i].name) << " "
                 << quoted(students[i].major) << " "
                 << students[i].grade << endl;
        }

        file.close();
    }

    // Add student
    void addStudent() {
        if (count == capacity)
            expandArray();

        Student s;

        cout << "Enter Student ID: ";
        if (!(cin >> s.id) || s.id <= 0) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        if (binarySearch(s.id) != -1) {
            cout << "That ID already exists!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Student Name: ";
        getline(cin, s.name);

        cout << "Enter Major: ";
        getline(cin, s.major);

        if (s.name.empty() || s.major.empty()) {
            cout << "Name and major cannot be empty!\n";
            return;
        }

        cout << "Enter Grade (0-100): ";
        if (!(cin >> s.grade) ||
            s.grade < 0 || s.grade > 100) {
            cout << "Invalid grade!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        students[count++] = s;
        sortStudents();
        saveToFile();

        cout << "Student added successfully!\n";
    }

    // Display all students
    void viewStudents() {
        if (count == 0) {
            cout << "No student records found.\n";
            return;
        }

        cout << "\nID        Name                Major               Grade\n";
        cout << "----------------------------------------------------------\n";

        for (int i = 0; i < count; i++) {
            students[i].display();
        }
    }

    // Search student
    void searchStudent() {
        int id;

        cout << "Enter Student ID to search: ";

        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        int result = binarySearch(id);

        if (result != -1) {
            cout << "\nStudent Found:\n";
            students[result].display();
        }
        else {
            cout << "Student not found.\n";
        }
    }

    // Update student
    void updateStudent() {
        int id;

        cout << "Enter Student ID to update: ";
        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        int index = binarySearch(id);

        if (index == -1) {
            cout << "Student not found.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter new name: ";
        string newName;
        getline(cin, newName);

        cout << "Enter new major: ";
        string newMajor;
        getline(cin, newMajor);

        double newGrade;
        cout << "Enter new grade: ";

        if (!(cin >> newGrade) ||
            newGrade < 0 || newGrade > 100) {
            cout << "Invalid grade!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        if (newName.empty() || newMajor.empty()) {
            cout << "Name and major cannot be empty!\n";
            return;
        }

        students[index].name = newName;
        students[index].major = newMajor;
        students[index].grade = newGrade;

        saveToFile();
        cout << "Student updated successfully!\n";
    }

    // Delete student
    void deleteStudent() {
        int id;

        cout << "Enter Student ID to delete: ";
        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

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

        cout << "Student deleted successfully!\n";
    }

    // Display statistics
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

            if (students[i].grade > highest)
                highest = students[i].grade;

            if (students[i].grade < lowest)
                lowest = students[i].grade;
        }

        cout << "\nTotal Students: " << count << endl;
        cout << "Average Grade: " << total / count << endl;
        cout << "Highest Grade: " << highest << endl;
        cout << "Lowest Grade: " << lowest << endl;
    }

    // Demonstrate pointers and data sizes
    void showDataInfo() {
        cout << "\n--- DATA TYPE SIZES ---\n";
        cout << "Integer: " << sizeof(int) << " bytes\n";
        cout << "Double: " << sizeof(double) << " bytes\n";
        cout << "Character: " << sizeof(char) << " bytes\n";
        cout << "Boolean: " << sizeof(bool) << " bytes\n";
        cout << "Student object: " << sizeof(Student) << " bytes\n";

        if (count > 0) {
            Student* ptr = students;
            cout << "\nPointer accessing first student:\n";
            cout << "Student ID: " << ptr->id << endl;
            cout << "Student Name: " << ptr->name << endl;
        }
    }
};

// Validate menu input
int getMenuChoice() {
    int choice;

    cout << "\nEnter choice: ";

    while (!(cin >> choice)) {
        cout << "Invalid input. Enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return choice;
}

// Main function
int main() {
    StudentManager manager;

    int role;

    cout << "====================================\n";
    cout << "   STUDENT RECORD MANAGEMENT SYSTEM\n";
    cout << "====================================\n";

    cout << "\nSelect User Role:\n";
    cout << "1. Admin\n";
    cout << "2. Regular User\n";
    cout << "3. Exit\n";

    role = getMenuChoice();

    if (role == 3) {
        cout << "Goodbye!\n";
        return 0;
    }

    if (role != 1 && role != 2) {
        cout << "Invalid role selection.\n";
        return 0;
    }

    bool isAdmin = (role == 1);
    int choice;

    do {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Add Student\n";
        cout << "2. View Students\n";
        cout << "3. Search Student\n";

        if (isAdmin) {
            cout << "4. Update Student\n";
            cout << "5. Delete Student\n";
            cout << "6. Display Statistics\n";
            cout << "7. Data Type Sizes and Pointers\n";
            cout << "8. Save and Exit\n";
        }
        else {
            cout << "4. Display Statistics\n";
            cout << "5. Data Type Sizes and Pointers\n";
            cout << "6. Exit\n";
        }

        cout << "===============================\n";

        choice = getMenuChoice();

        if (isAdmin) {
            switch (choice) {
                case 1: manager.addStudent(); break;
                case 2: manager.viewStudents(); break;
                case 3: manager.searchStudent(); break;
                case 4: manager.updateStudent(); break;
                case 5: manager.deleteStudent(); break;
                case 6: manager.statistics(); break;
                case 7: manager.showDataInfo(); break;
                case 8:
                    manager.saveToFile();
                    cout << "Records saved. Goodbye!\n";
                    break;
                default: cout << "Invalid choice\n";
            }
        }
        else {
            switch (choice) {
                case 1:
                    cout << "Permission denied. Admin only.\n";
                    break;
                case 2: manager.viewStudents(); break;
                case 3: manager.searchStudent(); break;
                case 4: manager.statistics(); break;
                case 5: manager.showDataInfo(); break;
                case 6: cout << "Goodbye!\n"; break;
                default: cout << "Invalid choice\n";
            }
        }

    } while ((isAdmin && choice != 8) ||
             (!isAdmin && choice != 6));

    return 0;
}
