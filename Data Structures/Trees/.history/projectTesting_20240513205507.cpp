#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Forward declarations
class Subject;
class Chapter;
class Question;

// Class representing a question
class Question {
public:
    string questionText;

    // Constructor
    Question(string text) : questionText(text) {}
};

// Class representing a chapter
class Chapter {
public:
    string chapterName;
    vector<Question> questions;

    // Constructor
    Chapter(string name) : chapterName(name) {}
};

// Class representing a subject
class Subject {
public:
    string subjectName;
    vector<Chapter> chapters;

    // Constructor
    Subject(string name) : subjectName(name) {}
};

// Class representing a class
class Class {
public:
    string className;
    vector<Subject> subjects;

    // Constructor
    Class(string name) : className(name) {}
};

// Class representing an educational institute
class EducationalInstitute {
public:
    string instituteName;
    vector<Class> classes;

    // Constructor
    EducationalInstitute(string name) : instituteName(name) {}
};

int main() {
    // Create an educational institute
    EducationalInstitute dps("DPS");

    // Add classes to the educational institute
    dps.classes.push_back(Class("Class 1"));
    dps.classes.push_back(Class("Class 2"));
    dps.classes.push_back(Class("Class 3"));

    // Add subjects to Class 1
    dps.classes[0].subjects.push_back(Subject("English"));
    dps.classes[0].subjects.push_back(Subject("Maths"));
    dps.classes[0].subjects.push_back(Subject("Geography"));

    // Add chapters to English in Class 1
    dps.classes[0].subjects[0].chapters.push_back(Chapter("Chapter 1"));
    dps.classes[0].subjects[0].chapters.push_back(Chapter("Chapter 2"));
    dps.classes[0].subjects[0].chapters.push_back(Chapter("Chapter 3"));

    // Add questions to Chapter 1 in English in Class 1
    dps.classes[0].subjects[0].chapters[0].questions.push_back(Question("Question 1"));
    dps.classes[0].subjects[0].chapters[0].questions.push_back(Question("Question 2"));
    dps.classes[0].subjects[0].chapters[0].questions.push_back(Question("Question 3"));

    // Display the educational institute structure
    cout << "Educational Institute: " << dps.instituteName << endl;
    cout << "Classes:" << endl;
    for (const auto& classObj : dps.classes) {
        cout << "- " << classObj.className << endl;
        cout << "  Subjects:" << endl;
        for (const auto& subject : classObj.subjects) {
            cout << "  - " << subject.subjectName << endl;
            cout << "    Chapters:" << endl;
            for (const auto& chapter : subject.chapters) {
                cout << "    - " << chapter.chapterName << endl;
                cout << "      Questions:" << endl;
                for (const auto& question : chapter.questions) {
                    cout << "      - " << question.questionText << endl;
                }
            }
        }
    }

    return 0;
}
