#include "student_manager.h"

#include <iostream>
#include <limits>
#include <string>

namespace {

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputBuffer();
            return value;
        }
        std::cout << "Invalid input. Please enter a number.\n";
        clearInputBuffer();
    }
}

std::string readLine(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

void printHeader() {
    std::cout << "\n========================================\n"
              << "     STUDENT MANAGEMENT SYSTEM\n"
              << "========================================\n";
}

void printMenu() {
    std::cout << "\n--- Main Menu ---\n"
              << "1. Add Student\n"
              << "2. Update Student\n"
              << "3. Delete Student\n"
              << "4. Display All Students\n"
              << "5. Search Student by ID\n"
              << "0. Exit\n"
              << "Enter your choice: ";
}

Student readStudentDetails(int defaultId = -1) {
    Student student{};

    if (defaultId == -1) {
        student.id = readInt("Enter Student ID: ");
    } else {
        std::cout << "Student ID: " << defaultId << " (unchanged)\n";
        student.id = defaultId;
    }

    student.name = readLine("Enter Name: ");
    student.age = readInt("Enter Age: ");
    student.course = readLine("Enter Course: ");
    student.email = readLine("Enter Email: ");

    return student;
}

void displayAllStudents(const StudentManager& manager) {
    const auto& students = manager.getAllStudents();

    if (students.empty()) {
        std::cout << "\nNo student records found.\n";
        return;
    }

    std::cout << "\n--- Student Records (" << students.size() << ") ---\n";
    for (const auto& student : students) {
        std::cout << "----------------------------------------\n";
        student.display();
    }
    std::cout << "----------------------------------------\n";
}

void handleAddStudent(StudentManager& manager) {
    std::cout << "\n--- Add New Student ---\n";
    Student student = readStudentDetails();

    if (manager.addStudent(student)) {
        std::cout << "\nStudent added successfully.\n";
    } else {
        std::cout << "\nFailed to add student. ID may already exist.\n";
    }
}

void handleUpdateStudent(StudentManager& manager) {
    std::cout << "\n--- Update Student ---\n";
    int id = readInt("Enter Student ID to update: ");

    Student* existing = manager.findStudent(id);
    if (existing == nullptr) {
        std::cout << "\nStudent with ID " << id << " not found.\n";
        return;
    }

    std::cout << "\nCurrent details:\n";
    existing->display();

    std::cout << "\nEnter new details (press Enter to keep current value):\n";

    Student updated = *existing;

    std::string input = readLine("New Name [" + updated.name + "]: ");
    if (!input.empty()) updated.name = input;

    input = readLine("New Age [" + std::to_string(updated.age) + "]: ");
    if (!input.empty()) {
        try {
            updated.age = std::stoi(input);
        } catch (...) {
            std::cout << "Invalid age. Keeping current value.\n";
        }
    }

    input = readLine("New Course [" + updated.course + "]: ");
    if (!input.empty()) updated.course = input;

    input = readLine("New Email [" + updated.email + "]: ");
    if (!input.empty()) updated.email = input;

    if (manager.updateStudent(id, updated)) {
        std::cout << "\nStudent updated successfully.\n";
    } else {
        std::cout << "\nFailed to update student.\n";
    }
}

void handleDeleteStudent(StudentManager& manager) {
    std::cout << "\n--- Delete Student ---\n";
    int id = readInt("Enter Student ID to delete: ");

    Student* existing = manager.findStudent(id);
    if (existing == nullptr) {
        std::cout << "\nStudent with ID " << id << " not found.\n";
        return;
    }

    std::cout << "\nStudent to delete:\n";
    existing->display();

    std::string confirm = readLine("Are you sure? (y/n): ");
    if (confirm == "y" || confirm == "Y") {
        if (manager.deleteStudent(id)) {
            std::cout << "\nStudent deleted successfully.\n";
        } else {
            std::cout << "\nFailed to delete student.\n";
        }
    } else {
        std::cout << "\nDeletion cancelled.\n";
    }
}

void handleSearchStudent(StudentManager& manager) {
    std::cout << "\n--- Search Student ---\n";
    int id = readInt("Enter Student ID: ");

    Student* student = manager.findStudent(id);
    if (student == nullptr) {
        std::cout << "\nStudent with ID " << id << " not found.\n";
        return;
    }

    std::cout << "\nStudent found:\n";
    student->display();
}

}  // namespace

int main() {
    StudentManager manager;

    if (manager.loadFromFile()) {
        std::cout << "Loaded existing student records.\n";
    } else {
        std::cout << "No existing data file found. Starting fresh.\n";
    }

    while (true) {
        printHeader();
        printMenu();

        int choice;
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                handleAddStudent(manager);
                break;
            case 2:
                handleUpdateStudent(manager);
                break;
            case 3:
                handleDeleteStudent(manager);
                break;
            case 4:
                displayAllStudents(manager);
                break;
            case 5:
                handleSearchStudent(manager);
                break;
            case 0:
                std::cout << "\nThank you for using Student Management System. Goodbye!\n";
                return 0;
            default:
                std::cout << "\nInvalid choice. Please select 0-5.\n";
                break;
        }

        readLine("\nPress Enter to continue...");
    }
}
