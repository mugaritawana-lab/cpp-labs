
#include "StudentInformationSystem.h"

#include <iostream>
#include <limits>
#include <string>
#include <vector>

// Records connect the domain objects to their IDs.
struct StudentRecord {
    int id;
    Student student;
};

struct CourseRecord {
    int id;
    std::string code;
    Course course;
    CourseSection section;
};

struct GradeRecord {
    int studentId;
    int courseId;
    Grade grade;
};

int readInt(const std::string& prompt) {
    int value;

    while (true) {
        std::cout << prompt;

        if (std::cin >> value) {
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            return value;
        }

        std::cout << "Please enter a valid whole number.\n";
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
    }
}

double readDouble(const std::string& prompt) {
    double value;

    while (true) {
        std::cout << prompt;

        if (std::cin >> value) {
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            return value;
        }

        std::cout << "Please enter a valid number.\n";
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
    }
}

std::string readText(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

bool studentExists(
    const std::vector<StudentRecord>& students, int id
) {
    for (const auto& record : students) {
        if (record.id == id) return true;
    }
    return false;
}

CourseRecord* findCourse(
    std::vector<CourseRecord>& courses, int id
) {
    for (auto& record : courses) {
        if (record.id == id) return &record;
    }
    return nullptr;
}

void registerStudent(
    StudentInformationSystem& system,
    std::vector<StudentRecord>& students
) {
    int id = readInt("Student ID: ");

    if (studentExists(students, id)) {
        std::cout << "A student with that ID already exists.\n";
        return;
    }

    std::string firstName = readText("First name: ");
    std::string lastName = readText("Last name: ");
    std::string email = readText("Email address: ");

    try {
        Student student(id, firstName, lastName, email);
        system.registerStudent(id);
        students.push_back({id, student});

        std::cout << "Student registered successfully.\n";
    } catch (const std::exception& error) {
        std::cout << "Registration failed: "
                  << error.what() << '\n';
    }
}

void addCourse(
    StudentInformationSystem& system,
    std::vector<CourseRecord>& courses
) {
    int id = readInt("Course ID: ");

    if (findCourse(courses, id) != nullptr) {
        std::cout << "A course with that ID already exists.\n";
        return;
    }

    std::string code = readText("Course code: ");
    std::string title = readText("Course title: ");
    int credits = readInt("Number of credits: ");

    try {
        Course course(id, 1, code, title, credits);
        CourseSection section(id, id, 30);

        system.addCourse(id);
        courses.push_back({id, code, course, section});

        std::cout << "Course added successfully.\n";
    } catch (const std::exception& error) {
        std::cout << "Course creation failed: "
                  << error.what() << '\n';
    }
}

void enrollStudent(
    std::vector<StudentRecord>& students,
    std::vector<CourseRecord>& courses
) {
    int studentId = readInt("Student ID: ");
    int courseId = readInt("Course ID: ");

    if (!studentExists(students, studentId)) {
        std::cout << "Student not found.\n";
        return;
    }

    CourseRecord* course = findCourse(courses, courseId);

    if (course == nullptr) {
        std::cout << "Course not found.\n";
        return;
    }

    if (!course->section.enrollStudent(studentId)) {
        std::cout << "Enrollment failed. The student may "
                     "already be enrolled or the section is full.\n";
        return;
    }

    std::cout << "Student enrolled successfully in "
              << course->code << ".\n";
}

void recordGrade(
    const std::vector<StudentRecord>& students,
    const std::vector<CourseRecord>& courses,
    std::vector<GradeRecord>& grades,
    int& nextGradeId
) {
    int studentId = readInt("Student ID: ");
    int courseId = readInt("Course ID: ");

    if (!studentExists(students, studentId)) {
        std::cout << "Student not found.\n";
        return;
    }

    const CourseRecord* course = nullptr;

    for (const auto& item : courses) {
        if (item.id == courseId) {
            course = &item;
            break;
        }
    }

    if (course == nullptr) {
        std::cout << "Course not found.\n";
        return;
    }

    if (!course->section.containsStudent(studentId)) {
        std::cout << "The student is not enrolled in this course.\n";
        return;
    }

    double score = readDouble("Enter score (0-100): ");

    try {
        Grade grade(nextGradeId, studentId, courseId);
        grade.recordScore(score);

        grades.push_back({studentId, courseId, grade});
        ++nextGradeId;

        std::cout << "Grade recorded successfully.\n";
        std::cout << "Percentage: " << grade.percentage() << "%\n";
        std::cout << "Letter grade: " << grade.getLetterGrade()
                  << '\n';
    } catch (const std::exception& error) {
        std::cout << "Grade recording failed: "
                  << error.what() << '\n';
    }
}

void displayStudent(
    const std::vector<StudentRecord>& students,
    const std::vector<CourseRecord>& courses,
    const std::vector<GradeRecord>& grades
) {
    int id = readInt("Enter student ID: ");

    for (const auto& record : students) {
        if (record.id != id) continue;

        std::cout << "\n--- STUDENT INFORMATION ---\n";
        std::cout << "ID: " << record.id << '\n';
        std::cout << "Name: " << record.student.getFullName() << '\n';
        std::cout << "Email: " << record.student.getEmail() << '\n';

        std::cout << "\nEnrolled courses:\n";
        bool foundCourse = false;

        for (const auto& course : courses) {
            if (course.section.containsStudent(id)) {
                std::cout << "- " << course.code
                          << ": " << course.course.getTitle()
                          << '\n';
                foundCourse = true;
            }
        }

        if (!foundCourse) {
            std::cout << "No courses enrolled.\n";
        }

        std::cout << "\nRecorded grades:\n";
        bool foundGrade = false;

        for (const auto& item : grades) {
            if (item.studentId == id) {
                std::cout << "- Course ID: " << item.courseId
                          << ", Score: " << item.grade.percentage()
                          << "%, Grade: "
                          << item.grade.getLetterGrade() << '\n';
                foundGrade = true;
            }
        }

        if (!foundGrade) {
            std::cout << "No grades recorded.\n";
        }

        return;
    }

    std::cout << "Student not found.\n";
}

void displayStatistics(
    const StudentInformationSystem& system,
    const std::vector<CourseRecord>& courses
) {
    std::cout << "\n--- SYSTEM STATISTICS ---\n";
    std::cout << "Registered students: "
              << system.studentCount() << '\n';
    std::cout << "Available courses: "
              << system.courseCount() << '\n';

    std::size_t totalEnrollments = 0;

    for (const auto& course : courses) {
        totalEnrollments += course.section.enrollmentCount();
    }

    std::cout << "Total enrollments: "
              << totalEnrollments << '\n';
}

void displayMenu() {
    std::cout << "\n====================================\n";
    std::cout << "     STUDENT INFORMATION SYSTEM\n";
    std::cout << "====================================\n";
    std::cout << "1. Register student\n";
    std::cout << "2. Add course\n";
    std::cout << "3. Enroll student in course\n";
    std::cout << "4. Record student grade\n";
    std::cout << "5. Display student information\n";
    std::cout << "6. Display system statistics\n";
    std::cout << "0. Exit\n";
    std::cout << "====================================\n";
}

int main() {
    StudentInformationSystem system;

    std::vector<StudentRecord> students;
    std::vector<CourseRecord> courses;
    std::vector<GradeRecord> grades;

    int nextGradeId = 1;
    bool running = true;

    while (running) {
        displayMenu();
        int choice = readInt("Choose an option: ");

        switch (choice) {
        case 1:
            registerStudent(system, students);
            break;
        case 2:
            addCourse(system, courses);
            break;
        case 3:
            enrollStudent(students, courses);
            break;
        case 4:
            recordGrade(students, courses, grades, nextGradeId);
            break;
        case 5:
            displayStudent(students, courses, grades);
            break;
        case 6:
            displayStatistics(system, courses);
            break;
        case 0:
            running = false;
            std::cout << "Exiting Student Information System.\n";
            break;
        default:
            std::cout << "Invalid option. Please try again.\n";
        }
    }

    return 0;
}
