#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

struct Student {
    int id;
    std::string name;
    int age;
    std::string course;
    std::string email;

    void display() const {
        std::cout << "  ID     : " << id << "\n"
                  << "  Name   : " << name << "\n"
                  << "  Age    : " << age << "\n"
                  << "  Course : " << course << "\n"
                  << "  Email  : " << email << "\n";
    }
};

#endif
