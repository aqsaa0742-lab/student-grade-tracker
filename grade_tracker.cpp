#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct Student {
    string name;
    vector<float> grades;
};

float average(const vector<float>& grades) {
    if (grades.empty()) return 0;
    float sum = 0;
    for (float g : grades) sum += g;
    return sum / grades.size();
}

string letterGrade(float avg) {
    if (avg >= 90) return "A";
    if (avg >= 80) return "B";
    if (avg >= 70) return "C";
    if (avg >= 60) return "D";
    return "F";
}

void printLine() {
    cout << "---------------------------------------------\n";
}

void addStudent(vector<Student>& students) {
    Student s;
    cout << "Enter student name: ";
    cin.ignore();
    getline(cin, s.name);
    students.push_back(s);
    cout << "Student \"" << s.name << "\" added!\n";
}

void addGrade(vector<Student>& students) {
    if (students.empty()) {
        cout << "No students found. Add a student first.\n";
        return;
    }

    cout << "\nSelect student:\n";
    for (int i = 0; i < (int)students.size(); i++)
        cout << "  " << i + 1 << ". " << students[i].name << "\n";

    int choice;
    cout << "Choice: ";
    cin >> choice;
    if (choice < 1 || choice > (int)students.size()) {
        cout << "Invalid choice.\n";
        return;
    }

    float grade;
    cout << "Enter grade (0-100): ";
    cin >> grade;
    if (grade < 0 || grade > 100) {
        cout << "Grade must be between 0 and 100.\n";
        return;
    }

    students[choice - 1].grades.push_back(grade);
    cout << "Grade added!\n";
}

void viewAll(const vector<Student>& students) {
    if (students.empty()) {
        cout << "No students found.\n";
        return;
    }

    printLine();
    cout << left << setw(20) << "Name"
         << setw(10) << "Grades"
         << setw(10) << "Average"
         << setw(6)  << "Grade" << "\n";
    printLine();

    for (const auto& s : students) {
        float avg = average(s.grades);
        cout << left << setw(20) << s.name;

        // Print grades inline
        string gradeList = "";
        for (int i = 0; i < (int)s.grades.size(); i++) {
            gradeList += to_string((int)s.grades[i]);
            if (i < (int)s.grades.size() - 1) gradeList += ",";
        }
        if (gradeList.empty()) gradeList = "none";

        cout << setw(10) << gradeList
             << setw(10) << (s.grades.empty() ? "-" : to_string(avg).substr(0, 5))
             << setw(6)  << (s.grades.empty() ? "-" : letterGrade(avg))
             << "\n";
    }
    printLine();
}

void viewStudent(const vector<Student>& students) {
    if (students.empty()) {
        cout << "No students found.\n";
        return;
    }

    cout << "\nSelect student:\n";
    for (int i = 0; i < (int)students.size(); i++)
        cout << "  " << i + 1 << ". " << students[i].name << "\n";

    int choice;
    cout << "Choice: ";
    cin >> choice;
    if (choice < 1 || choice > (int)students.size()) {
        cout << "Invalid choice.\n";
        return;
    }

    const Student& s = students[choice - 1];
    printLine();
    cout << "Student : " << s.name << "\n";
    cout << "Grades  : ";
    if (s.grades.empty()) {
        cout << "No grades yet.\n";
    } else {
        for (int i = 0; i < (int)s.grades.size(); i++) {
            cout << s.grades[i];
            if (i < (int)s.grades.size() - 1) cout << ", ";
        }
        cout << "\n";
        float avg = average(s.grades);
        cout << "Average : " << fixed << setprecision(2) << avg << "\n";
        cout << "Grade   : " << letterGrade(avg) << "\n";
    }
    printLine();
}

void removeStudent(vector<Student>& students) {
    if (students.empty()) {
        cout << "No students found.\n";
        return;
    }

    cout << "\nSelect student to remove:\n";
    for (int i = 0; i < (int)students.size(); i++)
        cout << "  " << i + 1 << ". " << students[i].name << "\n";

    int choice;
    cout << "Choice: ";
    cin >> choice;
    if (choice < 1 || choice > (int)students.size()) {
        cout << "Invalid choice.\n";
        return;
    }

    cout << "Removed \"" << students[choice - 1].name << "\".\n";
    students.erase(students.begin() + choice - 1);
}

int main() {
    vector<Student> students;
    int choice;

    cout << "========================================\n";
    cout << "       STUDENT GRADE TRACKER v1.0       \n";
    cout << "========================================\n";

    while (true) {
        cout << "\n  MENU\n";
        printLine();
        cout << "  1. Add Student\n";
        cout << "  2. Add Grade to Student\n";
        cout << "  3. View All Students\n";
        cout << "  4. View Student Details\n";
        cout << "  5. Remove Student\n";
        cout << "  6. Exit\n";
        printLine();
        cout << "  Choice: ";
        cin >> choice;

        cout << "\n";
        switch (choice) {
            case 1: addStudent(students);      break;
            case 2: addGrade(students);        break;
            case 3: viewAll(students);         break;
            case 4: viewStudent(students);     break;
            case 5: removeStudent(students);   break;
            case 6:
                cout << "Goodbye!\n";
                return 0;
            default:
                cout << "Invalid option. Try again.\n";
        }
    }
}
