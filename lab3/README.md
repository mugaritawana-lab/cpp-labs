Student Information System

**Laboratory Assignment 3 - Large-Scale Object-Oriented C++ Project**

# 1. Project Overview

The Student Information System (SIS) is a C++17 console application designed to manage academic and administrative processes in an educational institution.

The system models students, academic programs, courses, enrollment, examinations, grades, financial operations, library services, academic advising, and administrative reporting.

# 2. Technologies

- C++17
- CMake
- GoogleTest
- GCC / MinGW
- Doxygen
- gcov / gcovr
- Git

# 3. Project Structure

```text
lab3/
|-- include/
|   |-- StudentInformationSystem.h
|-- src/
|   |-- main.cpp
|   |-- StudentInformationSystem.cpp
|-- tests/
|   |-- StudentInformationSystemTests.cpp
|-- examples/
|-- docs/
|-- CMakeLists.txt
|-- Doxyfile
|-- README.md
|-- .gitignore
```

# 4. Object-Oriented Design

The project contains 63 ordinary classes and 15 custom exception classes.

The classes cover:

- People and user management
- Academic organization and course management
- Teaching, enrollment, and assessment
- Financial management
- Library management
- Communication and student services
- Administration and system services
- Additional academic and administrative operations

Important classes include `Student`, `Course`, `CourseSection`, `Instructor`, `Enrollment`, `Grade`, `Transcript`, `Payment`, `LibraryAccount`, `Loan`, `Registrar`, and `StudentInformationSystem`.

Additional classes include `CoursePrerequisite`, `DegreeRequirement`, `AcademicHold`, `FeeInstallment`, `LibraryFine`, `RoomAllocation`, `AdvisingPlan`, and `StudentStatusHistory`.

# 5. Fields, Methods, and Associations

Classes encapsulate their own data and operations.

Examples of modeled fields include:

- Student identifiers, names, email addresses, and profiles.
- Course identifiers, codes, titles, and credit values.
- Enrollment identifiers and student/course relationships.
- Grade scores, maximum scores, and letter grades.
- Invoice amounts and payment information.
- Book information, copies, loans, and reservations.

Important operations include:

- Registering students and adding courses.
- Checking course prerequisites.
- Enrolling and removing students from course sections.
- Recording grades and calculating grade results.
- Processing payments and managing financial records.
- Managing library loans and reservations.
- Checking graduation requirements.
- Creating advising plans and tracking student status.

Examples of associations:

- A student has a student profile.
- A department manages academic programs.
- A course has prerequisites and course sections.
- A course section contains enrolled students.
- An enrollment connects a student with a course.
- An invoice is associated with payments.
- A library account is associated with loans.
- An advising plan contains recommended courses.

# 6. Custom Exception Classes

The project defines 15 custom exceptions:

1. `StudentNotFoundException`
2. `CourseNotFoundException`
3. `EnrollmentException`
4. `DuplicateStudentException`
5. `InvalidGradeException`
6. `PaymentException`
7. `InsufficientCreditsException`
8. `ScheduleConflictException`
9. `LibraryAccountException`
10. `BookUnavailableException`
11. `ScholarshipException`
12. `UnauthorizedAccessException`
13. `InvalidDocumentException`
14. `GraduationRequirementsException`
15. `DuplicateCourseException`

These exceptions represent domain-specific error conditions and improve error handling.

# 7. Building the Project

Configure:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
```

Build:

```powershell
cmake --build build
```

# 8. Running the Application

```powershell
.\build\student_information_cli.exe
```

The console menu provides:

1. Register a student.
2. Add a course.
3. Enroll a student in a course.
4. Record a student grade.
5. Display student information.
6. Display system statistics.
0. Exit.

The current console implementation stores records in memory. Data is not persisted after the application exits.

# 9. Unit Testing

The project uses GoogleTest.

Run the tests:

```powershell
ctest --test-dir build --output-on-failure
```

The test suite covers class construction, validation, course management, enrollment, grade handling, academic advising, and other system operations.

# 10. Code Coverage

Configure a coverage build:

```powershell
cmake -S . -B build-coverage -G "MinGW Makefiles" -DCMAKE_CXX_FLAGS="--coverage -O0 -g" -DCMAKE_EXE_LINKER_FLAGS="--coverage"
```

Build and run tests:

```powershell
cmake --build build-coverage
ctest --test-dir build-coverage --output-on-failure
```

Generate the header coverage report:

```powershell
python -m gcovr -r . --filter 'include/StudentInformationSystem\.h' --print-summary build-coverage
```

## Latest verified header coverage

| Metric | Result |
|---|---:|
| Lines | 100.0% |
| Functions | 100.0% |
| Branches | 82.0% |
| Executable lines covered | 197 / 197 |
| Functions covered | 71 / 71 |

**Note:** These figures apply specifically to `include/StudentInformationSystem.h`, not the whole project.

# 11. Documentation

Generate Doxygen documentation:

```powershell
doxygen Doxyfile
```

Open:

```text
docs/html/index.html
```

# 12. Conclusion

The Student Information System demonstrates a large-scale C++ object-oriented model for educational institution management. It combines academic, administrative, financial, and library-related functionality with validation, exception handling, automated tests, and code coverage measurement.