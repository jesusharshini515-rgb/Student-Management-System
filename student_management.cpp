#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Student {
public:
    int roll;
    string name;
    float cgpa;

    void input() {
        cout << "Enter Roll Number: ";
        cin >> roll;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter CGPA: ";
        cin >> cgpa;
    }

    void display() const {
        cout << roll << "\t" << name << "\t" << cgpa << endl;
    }
};

vector<Student> students;

void loadFromFile() {
    students.clear();
    ifstream file("students.txt");
    Student s;
    while (file >> s.roll >> s.name >> s.cgpa) {
        students.push_back(s);
    }
    file.close();
}

void saveToFile() {
    ofstream file("students.txt");
    for (auto &s : students) {
        file << s.roll << " " << s.name << " " << s.cgpa << endl;
    }
    file.close();
}

void addStudent() {
    Student s;
    s.input();
    students.push_back(s);
    saveToFile();
    cout << "Student added successfully.\n";
}

void displayStudents() {
    cout << "Roll\tName\tCGPA\n";
    for (auto &s : students) {
        s.display();
    }
}

void searchStudent() {
    int r;
    cout << "Enter roll number to search: ";
    cin >> r;
    for (auto &s : students) {
        if (s.roll == r) {
            cout << "Student Found:\n";
            s.display();
            return;
        }
    }
    cout << "Student not found.\n";
}

int main() {
    int choice;
    loadFromFile();

    do {
        cout << "\n--- Student Management System ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
