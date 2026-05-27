/*
 * ============================================================
 *   Student Management System
 *   Console-based C++ application with file handling
 *   Features: Add, Update, Delete, Display student records
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

// ─── Data Structures ────────────────────────────────────────

struct Student {
    int    id;
    string name;
    string email;
    string course;
    float  gpa;
};

// ─── Constants ──────────────────────────────────────────────

const string DATA_FILE = "students.dat";
const string DELIMITER = "|";

// ─── Utility Functions ──────────────────────────────────────

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\n  Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printLine(char c = '-', int width = 60) {
    cout << "  " << string(width, c) << "\n";
}

void printHeader(const string& title) {
    clearScreen();
    cout << "\n";
    printLine('=');
    cout << "  " << setw(30 + title.size() / 2) << title << "\n";
    printLine('=');
    cout << "\n";
}

void printError(const string& msg) {
    cout << "\n  [ERROR] " << msg << "\n";
}

void printSuccess(const string& msg) {
    cout << "\n  [OK]    " << msg << "\n";
}

// ─── Input Helpers ──────────────────────────────────────────

string inputString(const string& prompt) {
    string val;
    cout << "  " << prompt;
    getline(cin, val);
    // trim whitespace
    size_t start = val.find_first_not_of(" \t");
    size_t end   = val.find_last_not_of(" \t");
    return (start == string::npos) ? "" : val.substr(start, end - start + 1);
}

int inputInt(const string& prompt) {
    int val;
    while (true) {
        cout << "  " << prompt;
        if (cin >> val) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printError("Invalid input. Please enter a whole number.");
    }
}

float inputFloat(const string& prompt) {
    float val;
    while (true) {
        cout << "  " << prompt;
        if (cin >> val) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printError("Invalid input. Please enter a number (e.g. 3.75).");
    }
}

// ─── File I/O ───────────────────────────────────────────────

// Serialise one Student to a pipe-delimited line
string serialise(const Student& s) {
    ostringstream oss;
    oss << s.id       << DELIMITER
        << s.name     << DELIMITER
        << s.email    << DELIMITER
        << s.course   << DELIMITER
        << fixed << setprecision(2) << s.gpa;
    return oss.str();
}

// Deserialise one pipe-delimited line back to a Student
bool deserialise(const string& line, Student& s) {
    istringstream iss(line);
    string token;

    try {
        if (!getline(iss, token, '|')) return false;
        s.id = stoi(token);

        if (!getline(iss, s.name,   '|')) return false;
        if (!getline(iss, s.email,  '|')) return false;
        if (!getline(iss, s.course, '|')) return false;
        if (!getline(iss, token,    '|') && !iss.eof()) return false;
        // token may be the last field (no trailing |)
        if (token.empty()) getline(iss, token);
        s.gpa = stof(token);
        return true;
    } catch (...) {
        return false;
    }
}

vector<Student> loadAll() {
    vector<Student> students;
    ifstream file(DATA_FILE);
    if (!file.is_open()) return students;          // file may not exist yet

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        Student s;
        if (deserialise(line, s))
            students.push_back(s);
    }
    file.close();
    return students;
}

bool saveAll(const vector<Student>& students) {
    ofstream file(DATA_FILE, ios::trunc);
    if (!file.is_open()) return false;

    for (const auto& s : students)
        file << serialise(s) << "\n";

    file.close();
    return true;
}

// ─── Auto-increment ID ──────────────────────────────────────

int nextId(const vector<Student>& students) {
    int maxId = 0;
    for (const auto& s : students)
        if (s.id > maxId) maxId = s.id;
    return maxId + 1;
}

// ─── Display Helpers ────────────────────────────────────────

void printTableHeader() {
    cout << "  " << left
         << setw(6)  << "ID"
         << setw(22) << "Name"
         << setw(26) << "Email"
         << setw(18) << "Course"
         << setw(6)  << "GPA"
         << "\n";
    printLine('-', 76);
}

void printStudentRow(const Student& s) {
    cout << "  " << left
         << setw(6)  << s.id
         << setw(22) << s.name
         << setw(26) << s.email
         << setw(18) << s.course
         << fixed << setprecision(2) << s.gpa
         << "\n";
}

// ─── CRUD Operations ────────────────────────────────────────

// ADD
void addStudent() {
    printHeader("ADD NEW STUDENT");

    Student s;
    vector<Student> students = loadAll();
    s.id = nextId(students);

    cout << "  Auto-assigned ID: " << s.id << "\n\n";

    s.name   = inputString("Full Name    : ");
    if (s.name.empty()) { printError("Name cannot be empty."); pauseScreen(); return; }

    s.email  = inputString("Email        : ");
    s.course = inputString("Course       : ");
    s.gpa    = inputFloat ("GPA (0-4.0)  : ");

    if (s.gpa < 0.0f || s.gpa > 4.0f) {
        printError("GPA must be between 0.0 and 4.0.");
        pauseScreen();
        return;
    }

    students.push_back(s);

    if (saveAll(students))
        printSuccess("Student record added successfully! (ID: " + to_string(s.id) + ")");
    else
        printError("Could not write to file.");

    pauseScreen();
}

// DISPLAY ALL
void displayAllStudents() {
    printHeader("ALL STUDENT RECORDS");

    vector<Student> students = loadAll();

    if (students.empty()) {
        cout << "  No student records found.\n";
        pauseScreen();
        return;
    }

    printTableHeader();
    for (const auto& s : students)
        printStudentRow(s);

    printLine('-', 76);
    cout << "  Total records: " << students.size() << "\n";
    pauseScreen();
}

// SEARCH / DISPLAY ONE
void searchStudent() {
    printHeader("SEARCH STUDENT");

    int id = inputInt("Enter Student ID to search: ");
    vector<Student> students = loadAll();

    auto it = find_if(students.begin(), students.end(),
                      [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        printError("No student found with ID " + to_string(id) + ".");
        pauseScreen();
        return;
    }

    cout << "\n";
    printLine('-', 50);
    cout << "  ID     : " << it->id     << "\n"
         << "  Name   : " << it->name   << "\n"
         << "  Email  : " << it->email  << "\n"
         << "  Course : " << it->course << "\n"
         << "  GPA    : " << fixed << setprecision(2) << it->gpa << "\n";
    printLine('-', 50);

    pauseScreen();
}

// UPDATE
void updateStudent() {
    printHeader("UPDATE STUDENT RECORD");

    int id = inputInt("Enter Student ID to update: ");
    vector<Student> students = loadAll();

    auto it = find_if(students.begin(), students.end(),
                      [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        printError("No student found with ID " + to_string(id) + ".");
        pauseScreen();
        return;
    }

    cout << "\n  Current record:\n";
    printLine('-', 50);
    cout << "  Name   : " << it->name   << "\n"
         << "  Email  : " << it->email  << "\n"
         << "  Course : " << it->course << "\n"
         << "  GPA    : " << fixed << setprecision(2) << it->gpa << "\n";
    printLine('-', 50);
    cout << "  (Leave blank to keep existing value)\n\n";

    string tmp;

    tmp = inputString("New Name   [" + it->name   + "]: ");
    if (!tmp.empty()) it->name = tmp;

    tmp = inputString("New Email  [" + it->email  + "]: ");
    if (!tmp.empty()) it->email = tmp;

    tmp = inputString("New Course [" + it->course + "]: ");
    if (!tmp.empty()) it->course = tmp;

    cout << "  New GPA    [" << fixed << setprecision(2) << it->gpa << "] (enter 0 to skip): ";
    float gpa;
    cin >> gpa;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (gpa > 0.0f) {
        if (gpa > 4.0f) { printError("GPA capped at 4.0."); gpa = 4.0f; }
        it->gpa = gpa;
    }

    if (saveAll(students))
        printSuccess("Student record updated successfully!");
    else
        printError("Could not write to file.");

    pauseScreen();
}

// DELETE
void deleteStudent() {
    printHeader("DELETE STUDENT RECORD");

    int id = inputInt("Enter Student ID to delete: ");
    vector<Student> students = loadAll();

    auto it = find_if(students.begin(), students.end(),
                      [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        printError("No student found with ID " + to_string(id) + ".");
        pauseScreen();
        return;
    }

    cout << "\n  Record to delete:\n";
    printLine('-', 50);
    cout << "  ID     : " << it->id     << "\n"
         << "  Name   : " << it->name   << "\n"
         << "  Email  : " << it->email  << "\n"
         << "  Course : " << it->course << "\n";
    printLine('-', 50);

    string confirm = inputString("Are you sure? (yes/no): ");
    if (confirm != "yes" && confirm != "y") {
        cout << "\n  Deletion cancelled.\n";
        pauseScreen();
        return;
    }

    students.erase(it);

    if (saveAll(students))
        printSuccess("Student record deleted successfully!");
    else
        printError("Could not write to file.");

    pauseScreen();
}

// ─── Main Menu ──────────────────────────────────────────────

void showMenu() {
    printHeader("STUDENT MANAGEMENT SYSTEM");

    vector<Student> students = loadAll();
    cout << "  Total Records: " << students.size() << "\n\n";

    printLine('-');
    cout << "  1.  Add New Student\n"
         << "  2.  Display All Students\n"
         << "  3.  Search Student by ID\n"
         << "  4.  Update Student Record\n"
         << "  5.  Delete Student Record\n"
         << "  6.  Exit\n";
    printLine('-');
    cout << "\n";
}

int main() {
    cout << "\n  Initialising Student Management System...\n";

    // Create data file if it doesn't exist
    ifstream test(DATA_FILE);
    if (!test.is_open()) {
        ofstream init(DATA_FILE);
        init.close();
    }
    test.close();

    int choice;
    do {
        showMenu();
        choice = inputInt("Enter your choice (1-6): ");

        switch (choice) {
            case 1: addStudent();       break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent();    break;
            case 4: updateStudent();    break;
            case 5: deleteStudent();    break;
            case 6:
                clearScreen();
                cout << "\n  Goodbye! All records saved to \"" << DATA_FILE << "\".\n\n";
                break;
            default:
                printError("Invalid choice. Please enter a number between 1 and 6.");
                pauseScreen();
        }
    } while (choice != 6);

    return 0;
}
