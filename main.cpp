#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    int marks[5];
    int total;
    float average;
    char grade;
};

// Function to calculate total, average, and grade
void calculateResult(Student &s) {
    s.total = 0;
    for (int i = 0; i < 5; i++) {
        s.total += s.marks[i];
    }
    s.average = s.total / 5.0;

    if (s.average >= 80) s.grade = 'A';
    else if (s.average >= 60) s.grade = 'B';
    else if (s.average >= 40) s.grade = 'C';
    else s.grade = 'F';
}

// Save student to file
void saveToFile(Student &s) {
    ofstream fout("students.txt", ios::app);
    if (fout.is_open()) {
        fout << s.rollNo << " "
             << s.name << " "
             << s.total << " "
             << fixed << setprecision(2) << s.average << " "
             << s.grade << endl;
        fout.close();
    } else {
        cout << "Error opening file!" << endl;
    }
}

// Add new student
void addStudent() {
    Student s;
    cout << "Enter Roll No: ";
    cin >> s.rollNo;
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, s.name);

    cout << "Enter marks of 5 subjects: ";
    for (int i = 0; i < 5; i++) {
        cin >> s.marks[i];
    }

    calculateResult(s);
    saveToFile(s);

    cout << "Student added successfully!\n";
}

// View all students
void viewStudents() {
    ifstream fin("students.txt");
    if (!fin.is_open()) {
        cout << "No records found!\n";
        return;
    }

    cout << left << setw(10) << "RollNo"
         << setw(20) << "Name"
         << setw(10) << "Total"
         << setw(10) << "Average"
         << setw(10) << "Grade" << endl;
    cout << "---------------------------------------------------------------\n";

    int rollNo, total;
    string name;
    float avg;
    char grade;

    while (fin >> rollNo >> name >> total >> avg >> grade) {
        cout << left << setw(10) << rollNo
             << setw(20) << name
             << setw(10) << total
             << setw(10) << avg
             << setw(10) << grade << endl;
    }
    fin.close();
}

// Search student by Roll No
void searchStudent() {
    int searchRoll;
    cout << "Enter Roll No to search: ";
    cin >> searchRoll;

    ifstream fin("students.txt");
    if (!fin.is_open()) {
        cout << "No records found!\n";
        return;
    }

    bool found = false;
    int rollNo, total;
    string name;
    float avg;
    char grade;

    while (fin >> rollNo >> name >> total >> avg >> grade) {
        if (rollNo == searchRoll) {
            cout << "Record Found:\n";
            cout << "Roll No: " << rollNo << endl;
            cout << "Name: " << name << endl;
            cout << "Total: " << total << endl;
            cout << "Average: " << avg << endl;
            cout << "Grade: " << grade << endl;
            found = true;
            break;
        }
    }
    if (!found) cout << "Student not found!\n";

    fin.close();
}

int main() {
    int choice;

    do {
        cout << "\n===== Student Result Management System =====\n";
        cout << "1. Add New Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search by Roll No\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 4);

    return 0;
}
