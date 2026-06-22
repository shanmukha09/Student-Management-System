#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "student.h"
#include <vector>
#include <string>

class StudentManager {
public:
    explicit StudentManager(const std::string& filename = "students.dat");

    bool loadFromFile();
    bool saveToFile() const;

    bool addStudent(const Student& student);
    bool updateStudent(int id, const Student& updated);
    bool deleteStudent(int id);
    Student* findStudent(int id);
    const std::vector<Student>& getAllStudents() const;

    int getNextId() const;

private:
    std::string filename_;
    std::vector<Student> students_;
};

#endif
