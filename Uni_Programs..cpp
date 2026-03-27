#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

struct User {
    string username;
    string password;
    string role;
};

struct Course {
    int id;
    string name;
    string code;
    int credits;
    string instructor;
    int seats;
    int enrolled;
};

vector<User> users = {
    {"admin", "admin123", "admin"},
    {"student1", "pass123", "student"},
    {"student2", "pass456", "student"}
};

vector<Course> courses = {
    {1, "Artificial Intelligence", "CS401", 3, "Dr. Ahmed", 30, 20},
    {2, "Cybersecurity", "CS402", 3, "Dr. Sara", 25, 15},
    {3, "Software Engineering", "CS301", 3, "Dr. Khan", 35, 30},
    {4, "Data Structures", "CS201", 3, "Dr. Ali", 40, 38},
    {5, "Database Systems", "CS302", 3, "Dr. Fatima", 30, 22},
    {6, "Computer Networks", "CS403", 3, "Dr. Hassan", 28, 18},
    {7, "Machine Learning", "CS404", 3, "Dr. Zara", 20, 12},
    {8, "Web Development", "CS303", 3, "Dr. Omar", 35, 25},
    {9, "Operating Systems", "CS304", 3, "Dr. Nadia", 30, 27},
    {10, "Cloud Computing", "CS405", 3, "Dr. Bilal", 25, 10}
};

User* loggedInUser = nullptr;

void clearScreen() {
    cout << "\n----------------------------------------\n";
}

User* login() {
    string uname, pass;
    cout << "\n=== CS Department Login ===\n";
    cout << "Username: ";
    cin >> uname;
    cout << "Password: ";
    cin >> pass;

    for (auto& u : users) {
        if (u.username == uname && u.password == pass) {
            cout << "\nLogin successful! Welcome, " << uname << " (" << u.role << ")\n";
            return &u;
        }
    }
    cout << "\nError: Invalid username or password.\n";
    return nullptr;
}

void displayCourses() {
    clearScreen();
    cout << left << setw(5) << "ID"
         << setw(30) << "Course Name"
         << setw(8)  << "Code"
         << setw(10) << "Credits"
         << setw(20) << "Instructor"
         << setw(8)  << "Seats"
         << setw(10) << "Enrolled" << "\n";
    cout << string(90, '-') << "\n";
    for (auto& c : courses) {
        cout << left << setw(5) << c.id
             << setw(30) << c.name
             << setw(8)  << c.code
             << setw(10) << c.credits
             << setw(20) << c.instructor
             << setw(8)  << c.seats
             << setw(10) << c.enrolled << "\n";
    }
}

void searchCourse() {
    string keyword;
    cout << "Enter course name or code to search: ";
    cin.ignore();
    getline(cin, keyword);

    bool found = false;
    for (auto& c : courses) {
        if (c.name.find(keyword) != string::npos || c.code.find(keyword) != string::npos) {
            cout << "\nFound: [" << c.code << "] " << c.name
                 << " | Instructor: " << c.instructor
                 << " | Seats Left: " << (c.seats - c.enrolled) << "\n";
            found = true;
        }
    }
    if (!found)
        cout << "Error: No course found with that name or code.\n";
}

void enrollCourse() {
    int id;
    cout << "Enter Course ID to enroll: ";
    if (!(cin >> id)) {
        cout << "Error: Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    for (auto& c : courses) {
        if (c.id == id) {
            if (c.enrolled >= c.seats) {
                cout << "Error: No seats available in " << c.name << ".\n";
            } else {
                c.enrolled++;
                cout << "Success! You enrolled in " << c.name << ". Seats left: " << (c.seats - c.enrolled) << "\n";
            }
            return;
        }
    }
    cout << "Error: Course ID " << id << " not found.\n";
}

void addCourse() {
    Course c;
    c.id = courses.size() + 1;
    cin.ignore();
    cout << "Course Name: ";
    getline(cin, c.name);
    cout << "Course Code: ";
    cin >> c.code;
    cout << "Credits: ";
    if (!(cin >> c.credits) || c.credits <= 0) {
        cout << "Error: Invalid credits value.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    cout << "Instructor: ";
    cin.ignore();
    getline(cin, c.instructor);
    cout << "Total Seats: ";
    if (!(cin >> c.seats) || c.seats <= 0) {
        cout << "Error: Invalid seat count.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    c.enrolled = 0;
    courses.push_back(c);
    cout << "Course '" << c.name << "' added successfully with ID " << c.id << ".\n";
}

void removeCourse() {
    int id;
    cout << "Enter Course ID to remove: ";
    if (!(cin >> id)) {
        cout << "Error: Invalid input.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    for (auto it = courses.begin(); it != courses.end(); ++it) {
        if (it->id == id) {
            cout << "Course '" << it->name << "' removed.\n";
            courses.erase(it);
            return;
        }
    }
    cout << "Error: Course ID " << id << " not found.\n";
}

void addUser() {
    User u;
    cout << "New Username: ";
    cin >> u.username;

    for (auto& existing : users) {
        if (existing.username == u.username) {
            cout << "Error: Username already exists.\n";
            return;
        }
    }

    cout << "Password: ";
    cin >> u.password;
    cout << "Role (admin/student): ";
    cin >> u.role;

    if (u.role != "admin" && u.role != "student") {
        cout << "Error: Role must be 'admin' or 'student'.\n";
        return;
    }

    users.push_back(u);
    cout << "User '" << u.username << "' added successfully.\n";
}

void studentMenu() {
    int choice;
    do {
        clearScreen();
        cout << "\n=== Student Menu ===\n";
        cout << "1. View All Courses\n";
        cout << "2. Search Course\n";
        cout << "3. Enroll in Course\n";
        cout << "4. Logout\n";
        cout << "Choice: ";

        if (!(cin >> choice)) {
            cout << "Error: Please enter a valid number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1: displayCourses(); break;
            case 2: searchCourse(); break;
            case 3: displayCourses(); enrollCourse(); break;
            case 4: cout << "Logged out.\n"; break;
            default: cout << "Error: Invalid option.\n";
        }
    } while (choice != 4);
}

void adminMenu() {
    int choice;
    do {
        clearScreen();
        cout << "\n=== Admin Menu ===\n";
        cout << "1. View All Courses\n";
        cout << "2. Add Course\n";
        cout << "3. Remove Course\n";
        cout << "4. Search Course\n";
        cout << "5. Add User\n";
        cout << "6. Logout\n";
        cout << "Choice: ";

        if (!(cin >> choice)) {
            cout << "Error: Please enter a valid number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1: displayCourses(); break;
            case 2: addCourse(); break;
            case 3: displayCourses(); removeCourse(); break;
            case 4: searchCourse(); break;
            case 5: addUser(); break;
            case 6: cout << "Logged out.\n"; break;
            default: cout << "Error: Invalid option.\n";
        }
    } while (choice != 6);
}

int main() {
    int attempts = 0;
    cout << "========================================\n";
    cout << "   CS Department Course Management\n";
    cout << "========================================\n";

    while (attempts < 3) {
        loggedInUser = login();
        if (loggedInUser) break;
        attempts++;
        if (attempts < 3)
            cout << "Attempts remaining: " << (3 - attempts) << "\n";
    }

    if (!loggedInUser) {
        cout << "\nError: Too many failed attempts. Exiting.\n";
        return 1;
    }

    if (loggedInUser->role == "admin")
        adminMenu();
    else
        studentMenu();

    return 0;
}
