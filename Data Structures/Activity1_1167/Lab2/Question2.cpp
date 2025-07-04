#include <iostream>
#include <list>
#include <string>

using namespace std;

class Student {
public:
    int rollNo;
    string name;
    int marks[3];

    Student(int rollNo, string name, int mark1, int mark2, int mark3) {
        this->rollNo = rollNo;
        this->name = name;
        marks[0] = mark1;
        marks[1] = mark2;
        marks[2] = mark3;
    }

    bool failedInMoreThanOne()  {
        int failedCount = 0;
        for (int i = 0; i < 3; ++i) {
            if (marks[i] < 40) {
                failedCount++;
            }
        }
        return failedCount > 1;
    }
};

int main() {
    list<Student> students;

    students.push_back(Student(1, "Ahmed", 35, 45, 55));
    students.push_back(Student(2, "Fatima", 60, 30, 45));
    students.push_back(Student(3, "Muhammad", 25, 35, 40));
    students.push_back(Student(4, "Ayesha", 55, 65, 75));
    students.push_back(Student(5, "Zainab", 40, 30, 35));
    students.push_back(Student(6, "Ali", 20, 25, 30));
    students.push_back(Student(7, "Sana", 45, 50, 35));
    students.push_back(Student(8, "Hassan", 60, 45, 55));
    students.push_back(Student(9, "Nimra", 30, 40, 50));
    students.push_back(Student(10, "Usman", 55, 65, 45));
    students.push_back(Student(11, "Hira", 35, 25, 15));
    students.push_back(Student(12, "Asad", 70, 80, 90));
    students.push_back(Student(13, "Mahnoor", 30, 45, 55));
    students.push_back(Student(14, "Bilal", 40, 35, 45));
    students.push_back(Student(15, "Aisha", 55, 50, 60));
    students.push_back(Student(16, "Fahad", 25, 30, 35));
    students.push_back(Student(17, "Zoya", 45, 40, 55));
    students.push_back(Student(18, "Imran", 60, 55, 65));
    students.push_back(Student(19, "Ayesha", 30, 20, 15));
    students.push_back(Student(20, "Hamza", 50, 55, 40));
    students.push_back(Student(21, "Noor", 65, 70, 75));
    students.push_back(Student(22, "Raza", 45, 60, 55));
    students.push_back(Student(23, "Amna", 25, 35, 45));
    students.push_back(Student(24, "Waqar", 40, 50, 30));
    students.push_back(Student(25, "Saim", 55, 60, 70));

    cout << "Students who have failed in more than one subject:\n";
    for ( auto& student : students) {
        if (student.failedInMoreThanOne()) {
            cout << "Roll No: " << student.rollNo << ", Name: " << student.name << endl;
        }
    }

    return 0;
}
