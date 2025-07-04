#include <iostream>
#include <string>

using namespace std;

// Static user types (replace with enum if needed)
const string USER_TYPE_TEACHER = "Teacher";
const string USER_TYPE_STUDENT = "Student";

// Placeholder user credentials (replace with proper authentication later)
const string TEACHER_USERNAME = "teacher";
const string TEACHER_PASSWORD = "password";

int main() {
  string user_type, username, password;

  // User type selection
  cout << "Welcome to the School Testing System!" << endl;
  cout << "Select user type (Teacher/Student): ";
  getline(cin, user_type);

  // User login
  cout << "Username: ";
  getline(cin, username);
  cout << "Password: ";
  getline(cin, password);

  // Validate login (replace with actual authentication)
  if (user_type == USER_TYPE_TEACHER && username == TEACHER_USERNAME && password == TEACHER_PASSWORD) {
    cout << "Login successful!" << endl;

    // Teacher options (replace with menu for adding, removing, modifying questions)
    string subject_name;
    cout << "Enter subject name: ";
    getline(cin, subject_name);

    string question_text, answer_a, answer_b, answer_c, answer_d, correct_answer;
    cout << "Enter question text: ";
    getline(cin, question_text);
    cout << "Enter answer A: ";
    getline(cin, answer_a);
    cout << "Enter answer B: ";
    getline(cin, answer_b);
    cout << "Enter answer C: ";
    getline(cin, answer_c);
    cout << "Enter answer D: ";
    getline(cin, answer_d);
    cout << "Enter correct answer (A, B, C, or D): ";
    getline(cin, correct_answer);

    // Simulate adding question (replace with actual logic)
    cout << "Question added to subject: " << subject_name << endl;
  } else {
    cout << "Invalid login credentials." << endl;
  }

  return 0;
}

