#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Course {
public:
    string courseName;
    int creditHours;
    double marks;
    double gradePoints;

    Course() : courseName(""), creditHours(0), marks(0), gradePoints(0) {}

    void calculateGradePoints() {
        if (marks >= 85) gradePoints = 4.0;
        else if (marks >= 75) gradePoints = 3.5;
        else if (marks >= 70) gradePoints = 3.0;
        else if (marks >= 65) gradePoints = 2.5;
        else if (marks >= 60) gradePoints = 2.0;
        else if (marks >= 55) gradePoints = 1.5;
        else if (marks >= 50) gradePoints = 1.0;
        else gradePoints = 0.0;
    }
};

bool isDuplicateCourseName(Course courses[], int enteredSoFar, const string& newName) {
    for (int j = 0; j < enteredSoFar; j++) {
        if (courses[j].courseName == newName) {
            return true;
        }
    }
    return false;
}

int main() {
    fstream file;
    string studentName;
    int totalSemesters;

    cout << "Enter student name: ";
    getline(cin, studentName);

    cout << "Enter number of semesters: ";
    cin >> totalSemesters;
    cin.ignore();

    double allSemTotalGP = 0;
    int allSemTotalCredits = 0;

    double semesterSGPAs[10]; 

    file.open("student_output.txt", ios::out);
    if (!file) {
        cout << "Error opening output file.\n";
        return 1;
    }

    file << "--- Student Academic Record ---\n";
    file << "Name: " << studentName << "\n";
    file << "Total Semesters: " << totalSemesters << "\n\n";

    for (int sem = 0; sem < totalSemesters; sem++) {
        int numCourses;
        cout << "\nSemester " << sem + 1 << ":\n";
        cout << "Enter number of courses: ";
        cin >> numCourses;
        cin.ignore();

        Course courses[10];
        double semGradePoints = 0;
        int semCreditHours = 0;

        for (int i = 0; i < numCourses; i++) {
            cout << "\nCourse " << i + 1 << ":\n";

            
            string cname;
            while (true) {
                cout << "Course name: ";
                getline(cin, cname);
                if (isDuplicateCourseName(courses, i, cname)) {
                    cout << "?? Error: Course name already entered. Please enter a unique course name.\n";
                } else {
                    break;
                }
            }
            courses[i].courseName = cname;

            cout << "Credit hours: ";
            cin >> courses[i].creditHours;
            cout << "Marks obtained: ";
            cin >> courses[i].marks;
            cin.ignore();

            courses[i].calculateGradePoints();

            semGradePoints += courses[i].gradePoints * courses[i].creditHours;
            semCreditHours += courses[i].creditHours;
        }

        double sgpa = (semCreditHours == 0) ? 0 : semGradePoints / semCreditHours;
        semesterSGPAs[sem] = sgpa;

        allSemTotalGP += semGradePoints;
        allSemTotalCredits += semCreditHours;

        
        file << "Semester " << sem + 1 << " Details:\n";
        for (int i = 0; i < numCourses; i++) {
            file << "  " << courses[i].courseName
                 << " | Credits: " << courses[i].creditHours
                 << " | Marks: " << courses[i].marks
                 << " | Grade Points: " << courses[i].gradePoints << "\n";
        }
        file << "SGPA (Semester " << sem + 1 << "): " << sgpa << "\n\n";
    }

    double cgpa = (allSemTotalCredits == 0) ? 0 : allSemTotalGP / allSemTotalCredits;

    file << "Final CGPA (All Semesters): " << cgpa << "\n";
    file.close();

    
    cout << "\n--- Final Report ---\n";
    cout << "Name: " << studentName << endl;
    for (int i = 0; i < totalSemesters; i++) {
        cout << "SGPA of Semester " << i + 1 << ": " << semesterSGPAs[i] << endl;
    }
    cout << "CGPA (All Semesters): " << cgpa << endl;

    return 0;
}



