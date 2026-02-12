#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class Student {
public:
    Student();
    Student(const std::string& name, const std::string& studentNumber, const std::string& email);

    std::string getName() const { return name; }
    std::string getStudentNumber() const { return studentNumber; }
    std::string getEmail() const { return email; }
    double getTutorial1() const { return tutorial1; }
    double getTutorial2() const { return tutorial2; }
    double getCoursework3() const { return coursework3; }
    double getCoursework4() const { return coursework4; }

    void setName(const std::string& n) { name = n; }
    void setStudentNumber(const std::string& sn) { studentNumber = sn; }
    void setEmail(const std::string& e) { email = e; }
    void setTutorial1(double m) { tutorial1 = m; }
    void setTutorial2(double m) { tutorial2 = m; }
    void setCoursework3(double m) { coursework3 = m; }
    void setCoursework4(double m) { coursework4 = m; }

    double calculateOverallMark() const;
    std::string getGradeClassification() const;
    double getRequiredMarkFor70() const;
    bool hasFirstThreeAssignments() const;
    bool hasAllMarks() const;

    static std::string getGradeClassificationFor(double overallMark);

private:
    std::string name;
    std::string studentNumber;
    std::string email;
    double tutorial1;
    double tutorial2;
    double coursework3;
    double coursework4;

    static const double WEIGHT_TUTORIAL1;
    static const double WEIGHT_TUTORIAL2;
    static const double WEIGHT_COURSEWORK3;
    static const double WEIGHT_COURSEWORK4;
};

#endif // STUDENT_H
