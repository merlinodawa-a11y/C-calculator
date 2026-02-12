#include "GradeCalculator.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <limits>

static void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static bool readMark(double& out, const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        double m;
        if (std::cin >> m) {
            if (m >= 0 && m <= 100) {
                out = m;
                clearInputBuffer();
                return true;
            }
            std::cout << "Mark must be between 0 and 100.\n";
        } else {
            clearInputBuffer();
            std::cout << "Invalid input.\n";
        }
    }
}

void displayMenu() {
    std::cout << "\n--- C++ Grade Calculator ---\n";
    std::cout << "1. Add a new student\n";
    std::cout << "2. List students (name, number, current total mark)\n";
    std::cout << "3. Input/update marks for assignments\n";
    std::cout << "4. Show a student's marks for all 4 assignments\n";
    std::cout << "5. Grade predictor (enter test grades)\n";
    std::cout << "6. Show students in grade order (highest to lowest)\n";
    std::cout << "7. Save data to file\n";
    std::cout << "8. Read data from file\n";
    std::cout << "9. Required mark for 70% (after first 3 assignments)\n";
    std::cout << "0. Exit\n";
    std::cout << "Choice: ";
}

void addStudent(std::vector<Student>& students) {
    std::string name, number, email;
    clearInputBuffer();
    std::cout << "Student name: ";
    std::getline(std::cin, name);
    std::cout << "Student number: ";
    std::getline(std::cin, number);
    std::cout << "Email address: ";
    std::getline(std::cin, email);
    students.push_back(Student(name, number, email));
    std::cout << "Student added.\n";
}

void listStudents(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students.\n";
        return;
    }
    std::cout << std::left << std::setw(25) << "Name" << std::setw(15) << "Number" << "Total Mark\n";
    std::cout << std::string(50, '-') << "\n";
    for (const auto& s : students) {
        double mark = s.calculateOverallMark();
        std::cout << std::left << std::setw(25) << s.getName() << std::setw(15) << s.getStudentNumber();
        if (mark >= 0)
            std::cout << std::fixed << std::setprecision(1) << mark << "%\n";
        else
            std::cout << "N/A\n";
    }
}

static int selectStudent(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students.\n";
        return -1;
    }
    for (size_t i = 0; i < students.size(); ++i)
        std::cout << (i + 1) << ". " << students[i].getName() << " (" << students[i].getStudentNumber() << ")\n";
    std::cout << "Select student number: ";
    int n;
    if (std::cin >> n && n >= 1 && static_cast<size_t>(n) <= students.size()) {
        clearInputBuffer();
        return static_cast<int>(n) - 1;
    }
    clearInputBuffer();
    std::cout << "Invalid selection.\n";
    return -1;
}

void updateMarks(std::vector<Student>& students) {
    int idx = selectStudent(students);
    if (idx < 0) return;
    Student& s = students[idx];
    std::cout << "1. Tutorial Exercises 1 (10%)\n2. Tutorial Exercises 2 (20%)\n";
    std::cout << "3. Practical Coursework 3 (30%)\n4. Practical Coursework 4 (40%)\n";
    std::cout << "Select assignment (1-4): ";
    int choice;
    if (!(std::cin >> choice) || choice < 1 || choice > 4) {
        clearInputBuffer();
        std::cout << "Invalid choice.\n";
        return;
    }
    double mark;
    if (!readMark(mark, "Enter mark (0-100): ")) return;
    switch (choice) {
        case 1: s.setTutorial1(mark); break;
        case 2: s.setTutorial2(mark); break;
        case 3: s.setCoursework3(mark); break;
        case 4: s.setCoursework4(mark); break;
    }
    std::cout << "Mark updated.\n";
}

void showStudentMarks(const std::vector<Student>& students) {
    int idx = selectStudent(students);
    if (idx < 0) return;
    const Student& s = students[idx];
    std::cout << s.getName() << " (" << s.getStudentNumber() << ")\n";
    std::cout << "Tutorial 1 (10%): " << (s.getTutorial1() >= 0 ? std::to_string(static_cast<int>(s.getTutorial1())) : "N/A") << "\n";
    std::cout << "Tutorial 2 (20%): " << (s.getTutorial2() >= 0 ? std::to_string(static_cast<int>(s.getTutorial2())) : "N/A") << "\n";
    std::cout << "Coursework 3 (30%): " << (s.getCoursework3() >= 0 ? std::to_string(static_cast<int>(s.getCoursework3())) : "N/A") << "\n";
    std::cout << "Coursework 4 (40%): " << (s.getCoursework4() >= 0 ? std::to_string(static_cast<int>(s.getCoursework4())) : "N/A") << "\n";
    double overall = s.calculateOverallMark();
    if (overall >= 0)
        std::cout << "Overall: " << std::fixed << std::setprecision(1) << overall << "% - " << s.getGradeClassification() << "\n";
    else
        std::cout << "Overall: N/A\n";
}

void gradePredictor() {
    double t1, t2, c3, c4;
    std::cout << "Enter test grades for prediction (0-100 each):\n";
    if (!readMark(t1, "Tutorial 1 (10%): ")) return;
    if (!readMark(t2, "Tutorial 2 (20%): ")) return;
    if (!readMark(c3, "Coursework 3 (30%): ")) return;
    if (!readMark(c4, "Coursework 4 (40%): ")) return;
    double overall = t1 * 0.10 + t2 * 0.20 + c3 * 0.30 + c4 * 0.40;
    std::cout << "Predicted overall: " << std::fixed << std::setprecision(1) << overall << "% - "
              << Student::getGradeClassificationFor(overall) << "\n";
}

void sortStudentsByGrade(std::vector<Student>& students) {
    std::sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        double ma = a.calculateOverallMark(), mb = b.calculateOverallMark();
        if (ma < 0 && mb < 0) return false;
        if (ma < 0) return false;
        if (mb < 0) return true;
        return ma > mb;
    });
}

void showStudentsSortedByGrade(std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students.\n";
        return;
    }
    sortStudentsByGrade(students);
    std::cout << std::left << std::setw(25) << "Name" << std::setw(15) << "Number" << "Total Mark\n";
    std::cout << std::string(50, '-') << "\n";
    for (const auto& s : students) {
        double mark = s.calculateOverallMark();
        std::cout << std::left << std::setw(25) << s.getName() << std::setw(15) << s.getStudentNumber();
        if (mark >= 0)
            std::cout << std::fixed << std::setprecision(1) << mark << "% - " << s.getGradeClassification() << "\n";
        else
            std::cout << "N/A\n";
    }
}

bool saveToFile(const std::vector<Student>& students, const std::string& filename) {
    std::ofstream out(filename);
    if (!out) {
        std::cout << "Could not open file for writing.\n";
        return false;
    }
    for (const auto& s : students) {
        out << s.getName() << "," << s.getStudentNumber() << "," << s.getEmail() << ","
            << s.getTutorial1() << "," << s.getTutorial2() << ","
            << s.getCoursework3() << "," << s.getCoursework4() << "\n";
    }
    std::cout << "Data saved to " << filename << "\n";
    return true;
}

bool loadFromFile(std::vector<Student>& students, const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        std::cout << "Could not open file (may not exist).\n";
        return false;
    }
    students.clear();
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string name, number, email, t1s, t2s, c3s, c4s;
        std::getline(iss, name, ',');
        std::getline(iss, number, ',');
        std::getline(iss, email, ',');
        std::getline(iss, t1s, ',');
        std::getline(iss, t2s, ',');
        std::getline(iss, c3s, ',');
        std::getline(iss, c4s);
        Student s(name, number, email);
        try {
            double t1 = std::stod(t1s), t2 = std::stod(t2s), c3 = std::stod(c3s), c4 = std::stod(c4s);
            if (t1 >= 0) s.setTutorial1(t1);
            if (t2 >= 0) s.setTutorial2(t2);
            if (c3 >= 0) s.setCoursework3(c3);
            if (c4 >= 0) s.setCoursework4(c4);
        } catch (...) {}
        students.push_back(s);
    }
    std::cout << "Loaded " << students.size() << " student(s) from " << filename << "\n";
    return true;
}

void showRequiredMarkFor70(const std::vector<Student>& students) {
    if (students.empty()) {
        std::cout << "No students.\n";
        return;
    }
    int idx = selectStudent(students);
    if (idx < 0) return;
    const Student& s = students[idx];
    if (!s.hasFirstThreeAssignments()) {
        std::cout << "First 3 assignment marks are required. Some are missing.\n";
        return;
    }
    double required = s.getRequiredMarkFor70();
    if (required < 0)
        std::cout << "Student already has 70% or above from first 3.\n";
    else if (required > 100)
        std::cout << "Cannot reach 70%: would need " << std::fixed << std::setprecision(1) << required << "% in assignment 4 (max 100).\n";
    else
        std::cout << "Required mark in Practical Coursework 4 to achieve 70% overall: "
                  << std::fixed << std::setprecision(1) << required << "%\n";
}
