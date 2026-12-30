#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;

struct Course {
    string name;
    double grade;    // grade point
    double credits;  // credit hours
};

// Ask until the user enters a number within [low, high]
double readNumber(const string& prompt, double low, double high) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high &&
            (cin.peek() == '\n' || cin.peek() == EOF)) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) {
            cout << "\nInput ended. Exiting.\n";
            exit(1);
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a number from " << low << " to " << high << ".\n";
    }
}

int readInteger(const string& prompt, int low, int high) {
    while (true) {
        double value = readNumber(prompt, low, high);
        if (value == static_cast<int>(value)) return static_cast<int>(value);
        cout << "Please enter a whole number.\n";
    }
}

int main() {
    cout << "===== CGPA CALCULATOR =====\n\n";

    int scale = readInteger("Grading scale (4 to 10, e.g. 4 or 10): ", 4, 10);
    int count = readInteger("Number of courses this semester: ", 1, 50);

    vector<Course> courses(count);
    double semesterCredits = 0, semesterPoints = 0;

    for (int i = 0; i < count; i++) {
        Course& c = courses[i];
        cout << "\nCourse " << i + 1 << "\n";
        cout << "Name: ";
        getline(cin, c.name);
        if (c.name.empty()) c.name = "Course " + to_string(i + 1);
        c.grade = readNumber("Grade point: ", 0, scale);
        c.credits = readNumber("Credit hours: ", 0.5, 30);

        semesterCredits += c.credits;
        semesterPoints += c.grade * c.credits;
    }

    cout << "\nPrevious semesters (enter 0 credits if this is your first)\n";
    double previousCredits = readNumber("Total previous credits: ", 0, 1000);
    double previousCgpa = 0;
    if (previousCredits > 0)
        previousCgpa = readNumber("Previous CGPA: ", 0, scale);

    double gpa = semesterPoints / semesterCredits;
    double totalCredits = previousCredits + semesterCredits;
    double totalPoints = previousCgpa * previousCredits + semesterPoints;
    double cgpa = totalPoints / totalCredits;

    cout << fixed << setprecision(2);
    cout << "\n===== RESULT =====\n";
    cout << left << setw(25) << "Course" << right << setw(8) << "Grade"
         << setw(10) << "Credits" << setw(10) << "Points" << "\n";
    cout << string(53, '-') << "\n";
    for (const Course& c : courses) {
        cout << left << setw(25) << c.name.substr(0, 24) << right
             << setw(8) << c.grade << setw(10) << c.credits
             << setw(10) << c.grade * c.credits << "\n";
    }
    cout << string(53, '-') << "\n";
    cout << "Semester credits      : " << semesterCredits << "\n";
    cout << "Semester grade points : " << semesterPoints << "\n";
    cout << "Semester GPA          : " << gpa << "\n";
    cout << "Total credits         : " << totalCredits << "\n";
    cout << "Overall CGPA          : " << cgpa << "\n";
    return 0;
}
