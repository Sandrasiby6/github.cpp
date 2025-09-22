#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Base class for student details
class Student {
public:
    string name;
    int age;
    int marks;
    int rollNo;
    static int count;

    Student(string n = "Unknown", int a = 18, int m = 0) {
        name = n;
        age = a;
        marks = m;
        rollNo = ++count;
    }

    void display() {
        cout << "Name: " << name << ", Age: " << age << ", Marks: " << marks << ", Roll No: " << rollNo << endl;
    }

    void validateName() {
        for (char c : name) {
            if (!isalpha(c)) {
                cout << "Invalid name! Re-enter: ";
                cin >> name;
                break;
            }
        }
    }

    void operator++() { marks += 10; }
    Student operator+(Student& s) { return Student(name, age, marks + s.marks); }
    Student operator-(Student& s) { return Student(name, age, marks - s.marks); }
};
int Student::count = 0;

// Academic class
class Academic {
public:
    int studentId;
    string course;

    void addAcademic() {
        cout << "Enter student ID: ";
        cin >> studentId;
        cout << "Enter course name: ";
        cin >> course;
        for (char c : course) {
            if (!isalpha(c)) {
                cout << "Invalid course! Re-enter: ";
                cin >> course;
                break;
            }
        }
    }
};

// Result class with inheritance
class Result : public Student, public Academic {
public:
    string grade;

    void computeGrade() {
        if (marks > 90) grade = "A";
        else if (marks > 80) grade = "B";
        else if (marks > 70) grade = "C";
        else if (marks > 60) grade = "D";
        else grade = "F";
    }

    void displayResult() {
        validateName();
        addAcademic();
        computeGrade();
        cout << "\n--- Final Record ---\n";
        display();
        cout << "Student ID: " << studentId << ", Course: " << course << ", Grade: " << grade << endl;
    }
};

int main() {
    Result r1;
    cout << "Enter student name and age:\n";
    cin >> r1.name >> r1.age;
    cout << "Enter marks:\n";
    cin >> r1.marks;
    r1.displayResult();

    // Demonstrate operator overloading
    Student s1("Sandra", 18, 85), s2("Shruthika", 18, 88);
    ++s1; ++s2;
    Student total = s1 + s2;
    Student diff = s2 - s1;

    cout << "\n--- Operator Overloading ---\n";
    s1.display();
    s2.display();
    cout << "Total Marks: "; total.display();
    cout << "Difference in Marks: "; diff.display();

    return 0;
}

