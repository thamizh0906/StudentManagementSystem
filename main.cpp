#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    int id;
    string name;
    int age;
    string course;
};

void addStudent() {
    Student s;
    ofstream file("students.txt", ios::app);

    cout << "\nEnter Student ID: ";
    cin >> s.id;
    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;
    cin.ignore();

    cout << "Enter Course: ";
    getline(cin, s.course);

    file << s.id << "|" << s.name << "|"
         << s.age << "|" << s.course << endl;

    file.close();
    cout << "\nStudent added successfully!\n";
}

void displayStudents() {
    ifstream file("students.txt");
    string line;

    cout << "\n--- Student Records ---\n";

    while (getline(file, line)) {
        cout << line << endl;
    }

    file.close();
}

void updateStudent() {
    int id;
    cout << "\nEnter Student ID to update: ";
    cin >> id;

    ifstream file("students.txt");
    ofstream temp("temp.txt");
    Student s;
    bool found = false;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        if (s.id == id) {
            found = true;
            cin.ignore();

            cout << "Enter New Name: ";
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;
            cin.ignore();

            cout << "Enter New Course: ";
            getline(cin, s.course);
        }

        temp << s.id << "|" << s.name << "|"
             << s.age << "|" << s.course << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nStudent updated successfully!\n";
    else
        cout << "\nStudent not found!\n";
}

void deleteStudent() {
    int id;
    cout << "\nEnter Student ID to delete: ";
    cin >> id;

    ifstream file("students.txt");
    ofstream temp("temp.txt");
    Student s;
    bool found = false;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        if (s.id == id) {
            found = true;
            continue;
        }

        temp << s.id << "|" << s.name << "|"
             << s.age << "|" << s.course << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nStudent deleted successfully!\n";
    else
        cout << "\nStudent not found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: cout << "Thank you!\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}