#include "GradeCalculator.h"
#include <iostream>

int main() {
    std::vector<Student> students;
    const std::string dataFile = "studentmarks.txt";

    while (true) {
        displayMenu();
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }
        switch (choice) {
            case 0:
                return 0;
            case 1:
                addStudent(students);
                break;
            case 2:
                listStudents(students);
                break;
            case 3:
                updateMarks(students);
                break;
            case 4:
                showStudentMarks(students);
                break;
            case 5:
                gradePredictor();
                break;
            case 6:
                showStudentsSortedByGrade(students);
                break;
            case 7:
                saveToFile(students, dataFile);
                break;
            case 8:
                loadFromFile(students, dataFile);
                break;
            case 9:
                showRequiredMarkFor70(students);
                break;
            default:
                std::cout << "Invalid option.\n";
        }
    }
}
