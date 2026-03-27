# CS Department Course Management System

A simple console-based C++ project made for managing courses in a Computer Science department. You can login as admin or student and do different things depending on your role.

---

## How to Run

Open the project in Dev-C++ and make sure you have `-std=c++11` enabled in compiler options (Tools > Compiler Options > check the box and type `-std=c++11`). Then just hit compile and run.

---

## Login Accounts

There are 3 accounts already set up in the program:

| Username | Password | Role    |
|----------|----------|---------|
| admin    | admin123 | Admin   |
| student1 | pass123  | Student |
| student2 | pass456  | Student |

> Note: if you type the wrong password 3 times the program will close automatically. So make sure you type it right. The admin account is the main one you want to use if you want to add or remove stuff.

---

## What You Can Do

**As a Student:**
- View all available courses
- Search for a course by name or code
- Enroll in a course (if seats are available)

**As an Admin:**
- Everything a student can do
- Add new courses
- Remove courses
- Add new user accounts

---

## Courses Available

The system comes with 10 courses already loaded:
- Artificial Intelligence
- Cybersecurity
- Software Engineering
- Data Structures
- Database Systems
- Computer Networks
- Machine Learning
- Web Development
- Operating Systems
- Cloud Computing

---

## Notes

- This project was made using C++ and runs fully in the console, no fancy UI or anything.
- All data resets when you close the program since there's no file saving.
- Passwords are plain text, its a student project so nothing too serious.
- Made and tested on Dev-C++ 5.11 with TDM-GCC compiler.
