#include "Student.h"
#include <cmath>

const double Student::WEIGHT_TUTORIAL1 = 0.10;
const double Student::WEIGHT_TUTORIAL2 = 0.20;
const double Student::WEIGHT_COURSEWORK3 = 0.30;
const double Student::WEIGHT_COURSEWORK4 = 0.40;

Student::Student()
    : tutorial1(-1), tutorial2(-1), coursework3(-1), coursework4(-1) {
}

Student::Student(const std::string& name, const std::string& studentNumber, const std::string& email)
    : name(name), studentNumber(studentNumber), email(email),
      tutorial1(-1), tutorial2(-1), coursework3(-1), coursework4(-1) {
}

double Student::calculateOverallMark() const {
    if (!hasAllMarks()) return -1;
    return tutorial1 * WEIGHT_TUTORIAL1 + tutorial2 * WEIGHT_TUTORIAL2
         + coursework3 * WEIGHT_COURSEWORK3 + coursework4 * WEIGHT_COURSEWORK4;
}

std::string Student::getGradeClassification() const {
    double mark = calculateOverallMark();
    return getGradeClassificationFor(mark);
}

std::string Student::getGradeClassificationFor(double overallMark) {
    if (overallMark < 0) return "N/A";
    if (overallMark < 40) return "Fail";
    if (overallMark < 50) return "Third Class Honours";
    if (overallMark < 60) return "Lower Second-Class Honours (2:2)";
    if (overallMark < 70) return "Upper Second-Class Honours (2:1)";
    return "First Class Honours";
}

double Student::getRequiredMarkFor70() const {
    if (!hasFirstThreeAssignments()) return -1;
    double fromFirstThree = tutorial1 * WEIGHT_TUTORIAL1 + tutorial2 * WEIGHT_TUTORIAL2 + coursework3 * WEIGHT_COURSEWORK3;
    double needed = (70.0 - fromFirstThree) / WEIGHT_COURSEWORK4;
    return needed;
}

bool Student::hasFirstThreeAssignments() const {
    return tutorial1 >= 0 && tutorial2 >= 0 && coursework3 >= 0;
}

bool Student::hasAllMarks() const {
    return tutorial1 >= 0 && tutorial2 >= 0 && coursework3 >= 0 && coursework4 >= 0;
}
