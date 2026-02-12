#ifndef GRADECALCULATOR_H
#define GRADECALCULATOR_H

#include "Student.h"
#include <vector>
#include <string>

void displayMenu();
void addStudent(std::vector<Student>& students);
void listStudents(const std::vector<Student>& students);
void updateMarks(std::vector<Student>& students);
void showStudentMarks(const std::vector<Student>& students);
void gradePredictor();
void sortStudentsByGrade(std::vector<Student>& students);
void showStudentsSortedByGrade(std::vector<Student>& students);
bool saveToFile(const std::vector<Student>& students, const std::string& filename);
bool loadFromFile(std::vector<Student>& students, const std::string& filename);
void showRequiredMarkFor70(const std::vector<Student>& students);

#endif // GRADECALCULATOR_H
