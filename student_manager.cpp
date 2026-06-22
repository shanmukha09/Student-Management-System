#include "student_manager.h"

#include <fstream>
#include <sstream>
#include <algorithm>

StudentManager::StudentManager(const std::string& filename)
    : filename_(filename) {}

bool StudentManager::loadFromFile() {
    students_.clear();
    std::ifstream file(filename_);

    if (!file.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::istringstream iss(line);
        Student student{};
        std::string token;

        if (!std::getline(iss, token, '|')) continue;
        student.id = std::stoi(token);

        if (!std::getline(iss, student.name, '|')) continue;
        if (!std::getline(iss, token, '|')) continue;
        student.age = std::stoi(token);
        if (!std::getline(iss, student.course, '|')) continue;
        if (!std::getline(iss, student.email, '|')) continue;

        students_.push_back(student);
    }

    return true;
}

bool StudentManager::saveToFile() const {
    std::ofstream file(filename_, std::ios::trunc);

    if (!file.is_open()) {
        return false;
    }

    for (const auto& student : students_) {
        file << student.id << '|'
             << student.name << '|'
             << student.age << '|'
             << student.course << '|'
             << student.email << '\n';
    }

    return true;
}

bool StudentManager::addStudent(const Student& student) {
    if (findStudent(student.id) != nullptr) {
        return false;
    }

    students_.push_back(student);
    return saveToFile();
}

bool StudentManager::updateStudent(int id, const Student& updated) {
    Student* existing = findStudent(id);
    if (existing == nullptr) {
        return false;
    }

    if (updated.id != id && findStudent(updated.id) != nullptr) {
        return false;
    }

    *existing = updated;
    return saveToFile();
}

bool StudentManager::deleteStudent(int id) {
    auto it = std::remove_if(students_.begin(), students_.end(),
                             [id](const Student& s) { return s.id == id; });

    if (it == students_.end()) {
        return false;
    }

    students_.erase(it, students_.end());
    return saveToFile();
}

Student* StudentManager::findStudent(int id) {
    for (auto& student : students_) {
        if (student.id == id) {
            return &student;
        }
    }
    return nullptr;
}

const std::vector<Student>& StudentManager::getAllStudents() const {
    return students_;
}

int StudentManager::getNextId() const {
    int maxId = 0;
    for (const auto& student : students_) {
        if (student.id > maxId) {
            maxId = student.id;
        }
    }
    return maxId + 1;
}
