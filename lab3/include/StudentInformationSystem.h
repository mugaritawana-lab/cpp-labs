#ifndef STUDENT_INFORMATION_SYSTEM_H
#define STUDENT_INFORMATION_SYSTEM_H

#include <string>
#include <vector>
#include <stdexcept>
#include <algorithm>

// 1. Address
class Address {
private:
    std::string street, city, state, postalCode, country;

public:
    Address() = default;

    Address(const std::string& street, const std::string& city,
            const std::string& state, const std::string& postalCode,
            const std::string& country)
        : street(street), city(city), state(state),
          postalCode(postalCode), country(country) {}

    std::string getFullAddress() const {
        return street + ", " + city + ", " + state + ", " +
               postalCode + ", " + country;
    }

    void updateCity(const std::string& value) {
        if (value.empty()) throw std::invalid_argument("City cannot be empty");
        city = value;
    }

    bool isComplete() const {
        return !street.empty() && !city.empty() &&
               !postalCode.empty() && !country.empty();
    }
};

// 2. ContactInfo
class ContactInfo {
private:
    std::string email, phone, emergencyPhone;

public:
    ContactInfo() = default;

    ContactInfo(const std::string& email, const std::string& phone)
        : email(email), phone(phone) {}

    void updateEmail(const std::string& value) {
        if (value.find('@') == std::string::npos)
            throw std::invalid_argument("Invalid email");
        email = value;
    }

    void updatePhone(const std::string& value) {
        if (value.empty()) throw std::invalid_argument("Phone cannot be empty");
        phone = value;
    }

    void setEmergencyPhone(const std::string& value) {
        emergencyPhone = value;
    }

    bool hasEmergencyContact() const {
        return !emergencyPhone.empty();
    }

    std::string getEmail() const { return email; }
    std::string getPhone() const { return phone; }
};

// 3. Person
class Person {
protected:
    int id;
    std::string firstName, lastName, dateOfBirth;
    Address address;
    ContactInfo contact;

public:
    Person() : id(0) {}

    Person(int id, const std::string& firstName,
           const std::string& lastName)
        : id(id), firstName(firstName), lastName(lastName) {
        if (id <= 0) throw std::invalid_argument("Invalid person ID");
    }

    std::string getFullName() const {
        return firstName + " " + lastName;
    }

    void changeName(const std::string& first, const std::string& last) {
        if (first.empty() || last.empty())
            throw std::invalid_argument("Name cannot be empty");
        firstName = first;
        lastName = last;
    }

    void setDateOfBirth(const std::string& value) {
        if (value.empty()) throw std::invalid_argument("Date cannot be empty");
        dateOfBirth = value;
    }

    void setAddress(const Address& value) { address = value; }
    void setContactInfo(const ContactInfo& value) { contact = value; }
    int getId() const { return id; }
};

// 4. StudentProfile
class StudentProfile {
private:
    std::string studentNumber, nationality, enrollmentDate, academicStatus;
    std::string preferredLanguage;
    bool internationalStudent = false;

public:
    StudentProfile() : academicStatus("Active") {}

    StudentProfile(const std::string& number, const std::string& nationality)
        : studentNumber(number), nationality(nationality),
          academicStatus("Active") {
        if (number.empty()) throw std::invalid_argument("Student number required");
    }

    void suspend() { academicStatus = "Suspended"; }
    void activate() { academicStatus = "Active"; }
    void graduate() { academicStatus = "Graduated"; }
    bool isActive() const { return academicStatus == "Active"; }
    bool isGraduated() const { return academicStatus == "Graduated"; }

    void setEnrollmentDate(const std::string& value) { enrollmentDate = value; }
    void setPreferredLanguage(const std::string& value) {
        preferredLanguage = value;
    }
    void setInternationalStudent(bool value) { internationalStudent = value; }

    std::string getStudentNumber() const { return studentNumber; }
    std::string getStatus() const { return academicStatus; }
};

// 5. Guardian
class Guardian {
private:
    int id;
    std::string fullName, relationship, phone, email;

public:
    Guardian() : id(0) {}

    Guardian(int id, const std::string& name,
             const std::string& relationship)
        : id(id), fullName(name), relationship(relationship) {
        if (id <= 0 || name.empty())
            throw std::invalid_argument("Invalid guardian");
    }

    void updatePhone(const std::string& value) { phone = value; }
    void updateEmail(const std::string& value) { email = value; }

    bool hasContactDetails() const {
        return !phone.empty() || !email.empty();
    }

    std::string getName() const { return fullName; }
    std::string getRelationship() const { return relationship; }
};

// 6. Permission
class Permission {
private:
    std::string name, description, resource;
    bool enabled;

public:
    Permission() : enabled(true) {}

    Permission(const std::string& name, const std::string& resource)
        : name(name), resource(resource), enabled(true) {
        if (name.empty()) throw std::invalid_argument("Permission name required");
    }

    void enable() { enabled = true; }
    void disable() { enabled = false; }
    bool isEnabled() const { return enabled; }

    bool appliesTo(const std::string& value) const {
        return enabled && resource == value;
    }
};

// 7. Role
class Role {
private:
    int id;
    std::string name, description;
    std::vector<Permission> permissions;

public:
    Role() : id(0) {}

    Role(int id, const std::string& name) : id(id), name(name) {
        if (id <= 0 || name.empty())
            throw std::invalid_argument("Invalid role");
    }

    void addPermission(const Permission& permission) {
        permissions.push_back(permission);
    }

    bool hasPermission(const std::string& resource) const {
        for (const auto& permission : permissions)
            if (permission.appliesTo(resource)) return true;
        return false;
    }

    void removeAllPermissions() { permissions.clear(); }
    std::size_t permissionCount() const { return permissions.size(); }
    std::string getName() const { return name; }
};

// 8. UserAccount
class UserAccount {
private:
    int id;
    std::string username, passwordHash, lastLogin;
    bool active, locked;
    Role role;

public:
    UserAccount() : id(0), active(true), locked(false) {}

    UserAccount(int id, const std::string& username)
        : id(id), username(username), active(true), locked(false) {
        if (id <= 0 || username.empty())
            throw std::invalid_argument("Invalid user account");
    }

    void setPasswordHash(const std::string& value) {
        if (value.empty()) throw std::invalid_argument("Password hash required");
        passwordHash = value;
    }

    void assignRole(const Role& value) { role = value; }
    void recordLogin(const std::string& date) {
        if (!active || locked) throw std::runtime_error("Account unavailable");
        lastLogin = date;
    }

    void deactivate() { active = false; }
    void activate() { active = true; locked = false; }
    void lock() { locked = true; }
    bool canLogin() const { return active && !locked; }
    bool canAccess(const std::string& resource) const {
        return canLogin() && role.hasPermission(resource);
    }

    std::string getUsername() const { return username; }
};

// 9. Student
class Student : public Person {
private:
    std::string email;
    StudentProfile profile;
    std::vector<Guardian> guardians;

public:
    Student() = default;

    Student(int id, const std::string& firstName,
            const std::string& lastName, const std::string& email)
        : Person(id, firstName, lastName), email(email) {}

    void updateEmail(const std::string& newEmail) {
        if (newEmail.empty() || newEmail.find('@') == std::string::npos)
            throw std::invalid_argument("Invalid email address");
        email = newEmail;
    }

    bool hasValidEmail() const {
        return email.find('@') != std::string::npos;
    }

    void assignProfile(const StudentProfile& value) { profile = value; }
    void addGuardian(const Guardian& value) { guardians.push_back(value); }

    bool hasGuardian() const { return !guardians.empty(); }
    std::size_t guardianCount() const { return guardians.size(); }

    std::string getEmail() const { return email; }
    std::string getFullName() const { return Person::getFullName(); }
    StudentProfile getProfile() const { return profile; }
};


// 10. Faculty
class Faculty {
private:
    int id;
    std::string name, deanName;
    std::vector<int> departmentIds;

public:
    Faculty() : id(0) {}
    Faculty(int id, const std::string& name) : id(id), name(name) {
        if (id <= 0 || name.empty()) throw std::invalid_argument("Invalid faculty");
    }
    void appointDean(const std::string& value) {
        if (value.empty()) throw std::invalid_argument("Dean name required");
        deanName = value;
    }
    void addDepartment(int departmentId) {
        if (departmentId <= 0) throw std::invalid_argument("Invalid department ID");
        if (std::find(departmentIds.begin(), departmentIds.end(), departmentId) == departmentIds.end())
            departmentIds.push_back(departmentId);
    }
    bool containsDepartment(int value) const {
        return std::find(departmentIds.begin(), departmentIds.end(), value) != departmentIds.end();
    }
    std::size_t departmentCount() const { return departmentIds.size(); }
    std::string getName() const { return name; }
};

// 11. Department
class Department {
private:
    int id, facultyId;
    std::string name, office, headName;
    std::vector<int> courseIds;

public:
    Department() : id(0), facultyId(0) {}
    Department(int id, int facultyId, const std::string& name)
        : id(id), facultyId(facultyId), name(name) {
        if (id <= 0 || facultyId <= 0 || name.empty())
            throw std::invalid_argument("Invalid department");
    }
    void appointHead(const std::string& value) {
        if (value.empty()) throw std::invalid_argument("Head name required");
        headName = value;
    }
    void setOffice(const std::string& value) { office = value; }
    void addCourse(int courseId) {
        if (courseId <= 0) throw std::invalid_argument("Invalid course ID");
        if (std::find(courseIds.begin(), courseIds.end(), courseId) == courseIds.end())
            courseIds.push_back(courseId);
    }
    bool offersCourse(int value) const {
        return std::find(courseIds.begin(), courseIds.end(), value) != courseIds.end();
    }
    std::size_t courseCount() const { return courseIds.size(); }
    int getFacultyId() const { return facultyId; }
};

// 12. AcademicProgram
class AcademicProgram {
private:
    int id, departmentId, durationYears;
    std::string name, degreeLevel, accreditationCode;
    std::vector<int> requiredCourseIds;

public:
    AcademicProgram() : id(0), departmentId(0), durationYears(0) {}
    AcademicProgram(int id, int departmentId, const std::string& name, int years)
        : id(id), departmentId(departmentId), durationYears(years), name(name) {
        if (id <= 0 || departmentId <= 0 || name.empty() || years <= 0)
            throw std::invalid_argument("Invalid academic program");
    }
    void setDegreeLevel(const std::string& value) { degreeLevel = value; }
    void setAccreditationCode(const std::string& value) { accreditationCode = value; }
    void addRequiredCourse(int courseId) {
        if (courseId <= 0) throw std::invalid_argument("Invalid course ID");
        if (std::find(requiredCourseIds.begin(), requiredCourseIds.end(), courseId) == requiredCourseIds.end())
            requiredCourseIds.push_back(courseId);
    }
    bool requiresCourse(int value) const {
        return std::find(requiredCourseIds.begin(), requiredCourseIds.end(), value) != requiredCourseIds.end();
    }
    bool canGraduateWith(const std::vector<int>& completed) const {
        for (int course : requiredCourseIds)
            if (std::find(completed.begin(), completed.end(), course) == completed.end()) return false;
        return true;
    }
    std::size_t requiredCourseCount() const { return requiredCourseIds.size(); }
};

// 13. Course
class Course {
private:
    int id, departmentId, credits;
    std::string code, title, description;
    std::vector<std::string> prerequisites;

public:
    Course() : id(0), departmentId(0), credits(0) {}
    Course(int id, int departmentId, const std::string& code,
           const std::string& title, int credits)
        : id(id), departmentId(departmentId), code(code), title(title), credits(credits) {
        if (id <= 0 || departmentId <= 0 || code.empty() || title.empty() || credits <= 0)
            throw std::invalid_argument("Invalid course");
    }
    void addPrerequisite(const std::string& value) {
        if (value.empty()) throw std::invalid_argument("Prerequisite required");
        if (std::find(prerequisites.begin(), prerequisites.end(), value) == prerequisites.end())
            prerequisites.push_back(value);
    }
    bool hasPrerequisite(const std::string& value) const {
        return std::find(prerequisites.begin(), prerequisites.end(), value) != prerequisites.end();
    }
    bool isEligible(const std::vector<std::string>& completed) const {
        for (const auto& item : prerequisites)
            if (std::find(completed.begin(), completed.end(), item) == completed.end()) return false;
        return true;
    }
    void updateDescription(const std::string& value) { description = value; }
    int getCredits() const { return credits; }
    std::string getTitle() const { return title; }
};

// 14. CourseSection
class CourseSection {
private:
    int id, courseId, instructorId, capacity;
    std::string sectionCode, deliveryMode;
    std::vector<int> enrolledStudentIds;

public:
    CourseSection() : id(0), courseId(0), instructorId(0), capacity(0) {}
    CourseSection(int id, int courseId, int capacity)
        : id(id), courseId(courseId), capacity(capacity), instructorId(0) {
        if (id <= 0 || courseId <= 0 || capacity <= 0)
            throw std::invalid_argument("Invalid course section");
    }
    void assignInstructor(int value) {
        if (value <= 0) throw std::invalid_argument("Invalid instructor ID");
        instructorId = value;
    }
    bool enrollStudent(int studentId) {
        if (studentId <= 0 || isFull() ||
            std::find(enrolledStudentIds.begin(), enrolledStudentIds.end(), studentId) != enrolledStudentIds.end())
            return false;
        enrolledStudentIds.push_back(studentId);
        return true;
    }
    bool removeStudent(int studentId) {
        auto it = std::find(enrolledStudentIds.begin(), enrolledStudentIds.end(), studentId);
        if (it == enrolledStudentIds.end()) return false;
        enrolledStudentIds.erase(it);
        return true;
    }
    bool isFull() const { return static_cast<int>(enrolledStudentIds.size()) >= capacity; }
    bool containsStudent(int value) const {
        return std::find(enrolledStudentIds.begin(), enrolledStudentIds.end(), value) != enrolledStudentIds.end();
    }
    void setDeliveryMode(const std::string& value) { deliveryMode = value; }
    std::size_t enrollmentCount() const { return enrolledStudentIds.size(); }
};

// 15. Curriculum
class Curriculum {
private:
    int id, programId, totalCredits;
    std::string version, effectiveDate, description;
    std::vector<int> courseIds;

public:
    Curriculum() : id(0), programId(0), totalCredits(0) {}
    Curriculum(int id, int programId, const std::string& version)
        : id(id), programId(programId), totalCredits(0), version(version) {
        if (id <= 0 || programId <= 0 || version.empty())
            throw std::invalid_argument("Invalid curriculum");
    }
    void addCourse(const Course& course) {
        if (std::find(courseIds.begin(), courseIds.end(), course.getCredits()) == courseIds.end()) {
            courseIds.push_back(course.getCredits());
            totalCredits += course.getCredits();
        }
    }
    bool meetsCreditRequirement(int required) const { return totalCredits >= required; }
    void setEffectiveDate(const std::string& value) { effectiveDate = value; }
    void updateDescription(const std::string& value) { description = value; }
    int getTotalCredits() const { return totalCredits; }
    std::size_t courseCount() const { return courseIds.size(); }
};

// 16. Semester
class Semester {
private:
    int id, academicYearId;
    std::string name, startDate, endDate;
    bool registrationOpen;

public:
    Semester() : id(0), academicYearId(0), registrationOpen(false) {}
    Semester(int id, int yearId, const std::string& name)
        : id(id), academicYearId(yearId), name(name), registrationOpen(false) {
        if (id <= 0 || yearId <= 0 || name.empty())
            throw std::invalid_argument("Invalid semester");
    }
    void setDates(const std::string& start, const std::string& end) {
        if (start.empty() || end.empty() || start > end)
            throw std::invalid_argument("Invalid semester dates");
        startDate = start;
        endDate = end;
    }
    void openRegistration() { registrationOpen = true; }
    void closeRegistration() { registrationOpen = false; }
    bool acceptsEnrollment() const { return registrationOpen; }
    bool containsDate(const std::string& date) const {
        return !startDate.empty() && date >= startDate && date <= endDate;
    }
    std::string getName() const { return name; }
};

// 17. AcademicYear
class AcademicYear {
private:
    int id;
    std::string label, startDate, endDate;
    bool active;

public:
    AcademicYear() : id(0), active(false) {}
    AcademicYear(int id, const std::string& label)
        : id(id), label(label), active(false) {
        if (id <= 0 || label.empty()) throw std::invalid_argument("Invalid academic year");
    }
    void setDates(const std::string& start, const std::string& end) {
        if (start.empty() || end.empty() || start > end)
            throw std::invalid_argument("Invalid academic year dates");
        startDate = start;
        endDate = end;
    }
    void activate() { active = true; }
    void deactivate() { active = false; }
    bool isActive() const { return active; }
    bool containsDate(const std::string& date) const {
        return !startDate.empty() && date >= startDate && date <= endDate;
    }
    std::string getLabel() const { return label; }
};

// 18. Classroom
class Classroom {
private:
    int id, capacity, buildingFloor;
    std::string roomNumber, buildingName, roomType;
    bool available;

public:
    Classroom() : id(0), capacity(0), buildingFloor(0), available(true) {}
    Classroom(int id, const std::string& room, int capacity)
        : id(id), roomNumber(room), capacity(capacity), buildingFloor(0), available(true) {
        if (id <= 0 || room.empty() || capacity <= 0)
            throw std::invalid_argument("Invalid classroom");
    }
    void reserve() {
        if (!available) throw std::runtime_error("Classroom unavailable");
        available = false;
    }
    void release() { available = true; }
    bool canAccommodate(int students) const {
        return available && students > 0 && students <= capacity;
    }
    void setBuilding(const std::string& value, int floor) {
        buildingName = value;
        buildingFloor = floor;
    }
    void setRoomType(const std::string& value) { roomType = value; }
    bool isAvailable() const { return available; }
};

// 19. Timetable
class Timetable {
private:
    int id, sectionId, classroomId;
    std::string day, startTime, endTime, termLabel;
    std::vector<std::string> exceptions;

public:
    Timetable() : id(0), sectionId(0), classroomId(0) {}
    Timetable(int id, int sectionId, int classroomId,
              const std::string& day, const std::string& start, const std::string& end)
        : id(id), sectionId(sectionId), classroomId(classroomId),
          day(day), startTime(start), endTime(end) {
        if (id <= 0 || sectionId <= 0 || classroomId <= 0 ||
            day.empty() || start.empty() || end.empty() || start >= end)
            throw std::invalid_argument("Invalid timetable");
    }
    bool overlaps(const Timetable& other) const {
        return day == other.day && startTime < other.endTime && other.startTime < endTime;
    }
    void addExceptionDate(const std::string& date) {
        if (!date.empty() && std::find(exceptions.begin(), exceptions.end(), date) == exceptions.end())
            exceptions.push_back(date);
    }
    bool isCancelledOn(const std::string& date) const {
        return std::find(exceptions.begin(), exceptions.end(), date) != exceptions.end();
    }
    void changeTime(const std::string& start, const std::string& end) {
        if (start.empty() || end.empty() || start >= end)
            throw std::invalid_argument("Invalid timetable time");
        startTime = start;
        endTime = end;
    }
    void setTermLabel(const std::string& value) { termLabel = value; }
    int getSectionId() const { return sectionId; }
};


// 20. Instructor
class Instructor {
private:
    int id, departmentId;
    std::string name, email, office;
    std::vector<int> assignedSections;

public:
    Instructor() : id(0), departmentId(0) {}
    Instructor(int id, int departmentId, const std::string& name)
        : id(id), departmentId(departmentId), name(name) {
        if (id <= 0 || departmentId <= 0 || name.empty())
            throw std::invalid_argument("Invalid instructor");
    }
    void assignSection(int sectionId) {
        if (sectionId <= 0) throw std::invalid_argument("Invalid section");
        if (std::find(assignedSections.begin(), assignedSections.end(), sectionId) == assignedSections.end())
            assignedSections.push_back(sectionId);
    }
    bool teachesSection(int sectionId) const {
        return std::find(assignedSections.begin(), assignedSections.end(), sectionId) != assignedSections.end();
    }
    void updateEmail(const std::string& value) {
        if (value.find('@') == std::string::npos) throw std::invalid_argument("Invalid email");
        email = value;
    }
    void setOffice(const std::string& value) { office = value; }
    std::size_t sectionCount() const { return assignedSections.size(); }
    int getDepartmentId() const { return departmentId; }
};

// 21. AcademicAdvisor
class AcademicAdvisor {
private:
    int id, departmentId, maximumStudents;
    std::string name, office, specialization;
    std::vector<int> adviseeIds;

public:
    AcademicAdvisor() : id(0), departmentId(0), maximumStudents(30) {}
    AcademicAdvisor(int id, int departmentId, const std::string& name, int maximum = 30)
        : id(id), departmentId(departmentId), maximumStudents(maximum), name(name) {
        if (id <= 0 || departmentId <= 0 || name.empty() || maximum <= 0)
            throw std::invalid_argument("Invalid academic advisor");
    }
    bool assignStudent(int studentId) {
        if (studentId <= 0 || static_cast<int>(adviseeIds.size()) >= maximumStudents ||
            std::find(adviseeIds.begin(), adviseeIds.end(), studentId) != adviseeIds.end())
            return false;
        adviseeIds.push_back(studentId);
        return true;
    }
    bool removeStudent(int studentId) {
        auto it = std::find(adviseeIds.begin(), adviseeIds.end(), studentId);
        if (it == adviseeIds.end()) return false;
        adviseeIds.erase(it);
        return true;
    }
    bool hasCapacity() const {
        return static_cast<int>(adviseeIds.size()) < maximumStudents;
    }
    void setSpecialization(const std::string& value) { specialization = value; }
    void setOffice(const std::string& value) { office = value; }
    std::size_t adviseeCount() const { return adviseeIds.size(); }
};

// 22. Enrollment
class Enrollment {
private:
    int id, studentId, sectionId;
    std::string enrollmentDate, status;
    double fee;
    bool paid;

public:
    Enrollment() : id(0), studentId(0), sectionId(0), fee(0), paid(false), status("Pending") {}
    Enrollment(int id, int studentId, int sectionId)
        : id(id), studentId(studentId), sectionId(sectionId), fee(0), paid(false), status("Pending") {
        if (id <= 0 || studentId <= 0 || sectionId <= 0)
            throw std::invalid_argument("Invalid enrollment");
    }
    void approve() {
        if (status != "Pending") throw std::runtime_error("Enrollment is not pending");
        status = "Approved";
    }
    void reject() {
        if (status != "Pending") throw std::runtime_error("Enrollment is not pending");
        status = "Rejected";
    }
    void cancel() {
        if (status == "Cancelled") throw std::runtime_error("Already cancelled");
        status = "Cancelled";
    }
    void recordPayment(double amount) {
        if (amount <= 0) throw std::invalid_argument("Invalid payment");
        paid = true;
    }
    void setFee(double value) {
        if (value < 0) throw std::invalid_argument("Invalid fee");
        fee = value;
    }
    bool isApproved() const { return status == "Approved"; }
    bool isActive() const { return status == "Approved" && paid; }
    std::string getStatus() const { return status; }
};

// 23. AttendanceRecord
class AttendanceRecord {
private:
    int id, studentId, sectionId;
    std::string date, notes;
    bool present, excused;

public:
    AttendanceRecord() : id(0), studentId(0), sectionId(0), present(false), excused(false) {}
    AttendanceRecord(int id, int studentId, int sectionId, const std::string& date)
        : id(id), studentId(studentId), sectionId(sectionId), date(date), present(false), excused(false) {
        if (id <= 0 || studentId <= 0 || sectionId <= 0 || date.empty())
            throw std::invalid_argument("Invalid attendance record");
    }
    void markPresent() { present = true; excused = false; }
    void markAbsent() { present = false; excused = false; }
    void excuseAbsence(const std::string& reason) {
        if (reason.empty()) throw std::invalid_argument("Reason required");
        present = false;
        excused = true;
        notes = reason;
    }
    bool countsAsAbsence() const { return !present && !excused; }
    void updateNotes(const std::string& value) { notes = value; }
    bool isPresent() const { return present; }
    bool isExcused() const { return excused; }
};

// 24. Grade
class Grade {
private:
    int id, studentId, courseId;
    double score, maximumScore;
    std::string letterGrade, feedback;

public:
    Grade() : id(0), studentId(0), courseId(0), score(0), maximumScore(100) {}
    Grade(int id, int studentId, int courseId, double maximum = 100)
        : id(id), studentId(studentId), courseId(courseId), score(0), maximumScore(maximum) {
        if (id <= 0 || studentId <= 0 || courseId <= 0 || maximum <= 0)
            throw std::invalid_argument("Invalid grade");
    }
    void recordScore(double value) {
        if (value < 0 || value > maximumScore)
            throw std::invalid_argument("Score outside allowed range");
        score = value;
        if (value >= 90) letterGrade = "A";
        else if (value >= 80) letterGrade = "B";
        else if (value >= 70) letterGrade = "C";
        else if (value >= 60) letterGrade = "D";
        else letterGrade = "F";
    }
    bool isPassing(double threshold = 60) const { return score >= threshold; }
    double percentage() const { return score / maximumScore * 100.0; }
    void setFeedback(const std::string& value) { feedback = value; }
    std::string getLetterGrade() const { return letterGrade; }
};

// 25. Assessment
class Assessment {
private:
    int id, courseId;
    std::string title, type, dueDate;
    double maximumScore, weight;
    bool published;

public:
    Assessment() : id(0), courseId(0), maximumScore(100), weight(0), published(false) {}
    Assessment(int id, int courseId, const std::string& title, double maximum)
        : id(id), courseId(courseId), title(title), maximumScore(maximum), weight(0), published(false) {
        if (id <= 0 || courseId <= 0 || title.empty() || maximum <= 0)
            throw std::invalid_argument("Invalid assessment");
    }
    void setWeight(double value) {
        if (value < 0 || value > 100) throw std::invalid_argument("Invalid weight");
        weight = value;
    }
    void setDueDate(const std::string& value) { dueDate = value; }
    void publish() { published = true; }
    void unpublish() { published = false; }
    bool isOverdue(const std::string& today) const {
        return !dueDate.empty() && today > dueDate;
    }
    bool isPublished() const { return published; }
    double weightedScore(double score) const {
        if (score < 0 || score > maximumScore) throw std::invalid_argument("Invalid score");
        return (score / maximumScore) * weight;
    }
};

// 26. Exam
class Exam {
private:
    int id, courseId, durationMinutes, totalMarks;
    std::string title, examDate, location;
    bool scheduled, completed;

public:
    Exam() : id(0), courseId(0), durationMinutes(0), totalMarks(0), scheduled(false), completed(false) {}
    Exam(int id, int courseId, const std::string& title, int duration, int marks)
        : id(id), courseId(courseId), title(title), durationMinutes(duration),
          totalMarks(marks), scheduled(false), completed(false) {
        if (id <= 0 || courseId <= 0 || title.empty() || duration <= 0 || marks <= 0)
            throw std::invalid_argument("Invalid exam");
    }
    void schedule(const std::string& date, const std::string& place) {
        if (date.empty() || place.empty() || completed)
            throw std::invalid_argument("Invalid exam schedule");
        examDate = date;
        location = place;
        scheduled = true;
    }
    void reschedule(const std::string& date) {
        if (!scheduled || completed || date.empty())
            throw std::runtime_error("Exam cannot be rescheduled");
        examDate = date;
    }
    void markCompleted() {
        if (!scheduled) throw std::runtime_error("Exam is not scheduled");
        completed = true;
    }
    bool isUpcoming(const std::string& today) const {
        return scheduled && !completed && examDate > today;
    }
    bool isCompleted() const { return completed; }
    int getTotalMarks() const { return totalMarks; }
};

// 27. ExamResult
class ExamResult {
private:
    int id, examId, studentId;
    double marksObtained, maximumMarks;
    std::string remarks, grade;
    bool published;

public:
    ExamResult() : id(0), examId(0), studentId(0), marksObtained(0), maximumMarks(100), published(false) {}
    ExamResult(int id, int examId, int studentId, double maximum)
        : id(id), examId(examId), studentId(studentId), marksObtained(0),
          maximumMarks(maximum), published(false) {
        if (id <= 0 || examId <= 0 || studentId <= 0 || maximum <= 0)
            throw std::invalid_argument("Invalid exam result");
    }
    void recordMarks(double value) {
        if (value < 0 || value > maximumMarks)
            throw std::invalid_argument("Invalid exam marks");
        marksObtained = value;
    }
    void publish() { published = true; }
    void withdrawPublication() { published = false; }
    void setRemarks(const std::string& value) { remarks = value; }
    double percentage() const { return marksObtained / maximumMarks * 100.0; }
    bool passed(double threshold = 50) const { return percentage() >= threshold; }
    bool isPublished() const { return published; }
};

// 28. Transcript
class Transcript {
private:
    int id, studentId;
    std::vector<std::string> courseCodes, grades;
    std::string issueDate, institutionName;
    bool official;

public:
    Transcript() : id(0), studentId(0), official(false) {}
    Transcript(int id, int studentId, const std::string& institution)
        : id(id), studentId(studentId), institutionName(institution), official(false) {
        if (id <= 0 || studentId <= 0 || institution.empty())
            throw std::invalid_argument("Invalid transcript");
    }
    void addCourseResult(const std::string& code, const std::string& grade) {
        if (code.empty() || grade.empty()) throw std::invalid_argument("Invalid course result");
        courseCodes.push_back(code);
        grades.push_back(grade);
    }
    void setIssueDate(const std::string& value) { issueDate = value; }
    void certify() {
        if (courseCodes.empty() || issueDate.empty())
            throw std::runtime_error("Transcript is incomplete");
        official = true;
    }
    bool containsCourse(const std::string& code) const {
        return std::find(courseCodes.begin(), courseCodes.end(), code) != courseCodes.end();
    }
    std::size_t resultCount() const { return grades.size(); }
    bool isOfficial() const { return official; }
};

// 29. GPAReport
class GPAReport {
private:
    int id, studentId;
    double gpa, totalCredits;
    std::string period, classification;
    std::vector<double> gradePoints;

public:
    GPAReport() : id(0), studentId(0), gpa(0), totalCredits(0) {}
    GPAReport(int id, int studentId, const std::string& period)
        : id(id), studentId(studentId), gpa(0), totalCredits(0), period(period) {
        if (id <= 0 || studentId <= 0 || period.empty())
            throw std::invalid_argument("Invalid GPA report");
    }
    void addGradePoints(double points, double credits) {
        if (points < 0 || points > 4 || credits <= 0)
            throw std::invalid_argument("Invalid grade points or credits");
        gradePoints.push_back(points * credits);
        totalCredits += credits;
    }
    void calculate() {
        if (totalCredits <= 0) throw std::runtime_error("No credits available");
        double total = 0;
        for (double value : gradePoints) total += value;
        gpa = total / totalCredits;
        if (gpa >= 3.7) classification = "Excellent";
        else if (gpa >= 3.0) classification = "Good";
        else if (gpa >= 2.0) classification = "Satisfactory";
        else classification = "Academic Warning";
    }
    bool isEligibleForHonors() const { return gpa >= 3.5; }
    double getGPA() const { return gpa; }
    std::string getClassification() const { return classification; }
};


// ==================== BATCH 4: FINANCE, LIBRARY AND STUDENT SUPPORT ====================

class FeeStructure {
private:
    int id;
    double tuitionFee;
    double laboratoryFee;
    double libraryFee;
public:
    FeeStructure(int i = 0, double t = 0, double l = 0, double b = 0)
        : id(i), tuitionFee(t), laboratoryFee(l), libraryFee(b) {
        if (i < 0 || t < 0 || l < 0 || b < 0)
            throw std::invalid_argument("Invalid fee structure");
    }
    double calculateTotal() const { return tuitionFee + laboratoryFee + libraryFee; }
    void updateFees(double t, double l, double b) {
        if (t < 0 || l < 0 || b < 0) throw std::invalid_argument("Fees cannot be negative");
        tuitionFee = t; laboratoryFee = l; libraryFee = b;
    }
    bool isFree() const { return calculateTotal() == 0; }
    int getId() const { return id; }
};

class Invoice {
private:
    int id;
    int studentId;
    double amount;
    double amountPaid;
    bool cancelled;
public:
    Invoice(int i = 0, int s = 0, double a = 0)
        : id(i), studentId(s), amount(a), amountPaid(0), cancelled(false) {
        if (i <= 0 || s <= 0 || a < 0) throw std::invalid_argument("Invalid invoice");
    }
    bool recordPayment(double value) {
        if (cancelled || value <= 0 || value > getBalance()) return false;
        amountPaid += value;
        return true;
    }
    double getBalance() const { return amount - amountPaid; }
    bool isPaid() const { return getBalance() == 0; }
    void cancel() {
        if (amountPaid > 0) throw std::runtime_error("Cannot cancel a partially paid invoice");
        cancelled = true;
    }
    bool isCancelled() const { return cancelled; }
    int getStudentId() const { return studentId; }
};

class Payment {
private:
    int id;
    int invoiceId;
    double amount;
    std::string method;
    bool successful;
public:
    Payment(int i = 0, int invoice = 0, double a = 0, const std::string& m = "Cash")
        : id(i), invoiceId(invoice), amount(a), method(m), successful(false) {
        if (i <= 0 || invoice <= 0 || a <= 0 || m.empty())
            throw std::invalid_argument("Invalid payment");
    }
    bool process(Invoice& invoice) {
        if (successful || invoice.getStudentId() <= 0) return false;
        if (!invoice.recordPayment(amount)) return false;
        successful = true;
        return true;
    }
    bool isSuccessful() const { return successful; }
    std::string getMethod() const { return method; }
    int getInvoiceId() const { return invoiceId; }
};

class Scholarship {
private:
    int id;
    std::string name;
    double amount;
    double minimumGPA;
    bool active;
public:
    Scholarship(int i = 0, const std::string& n = "", double a = 0, double g = 0)
        : id(i), name(n), amount(a), minimumGPA(g), active(true) {
        if (i <= 0 || n.empty() || a < 0 || g < 0 || g > 4)
            throw std::invalid_argument("Invalid scholarship");
    }
    bool isEligible(double gpa) const {
        return active && gpa >= minimumGPA && gpa <= 4.0;
    }
    void deactivate() { active = false; }
    void activate() { active = true; }
    double getAmount() const { return amount; }
    std::string getName() const { return name; }
};

class FinancialAidApplication {
private:
    int id;
    int studentId;
    double requestedAmount;
    std::string status;
    std::string reason;
public:
    FinancialAidApplication(int i = 0, int s = 0, double a = 0)
        : id(i), studentId(s), requestedAmount(a), status("Pending") {
        if (i <= 0 || s <= 0 || a <= 0)
            throw std::invalid_argument("Invalid financial aid application");
    }
    void approve(double amount) {
        if (status != "Pending" || amount <= 0 || amount > requestedAmount)
            throw std::runtime_error("Cannot approve this application");
        status = "Approved";
    }
    void reject(const std::string& explanation) {
        if (status != "Pending" || explanation.empty())
            throw std::runtime_error("Cannot reject this application");
        reason = explanation;
        status = "Rejected";
    }
    bool isPending() const { return status == "Pending"; }
    std::string getStatus() const { return status; }
    int getStudentId() const { return studentId; }
};

class Refund {
private:
    int id;
    int paymentId;
    double amount;
    bool processed;
public:
    Refund(int i = 0, int p = 0, double a = 0)
        : id(i), paymentId(p), amount(a), processed(false) {
        if (i <= 0 || p <= 0 || a <= 0) throw std::invalid_argument("Invalid refund");
    }
    bool process() {
        if (processed) return false;
        processed = true;
        return true;
    }
    bool isProcessed() const { return processed; }
    double getAmount() const { return amount; }
    int getPaymentId() const { return paymentId; }
};

class LibraryAccount {
private:
    int studentId;
    std::vector<int> borrowedCopyIds;
    std::size_t borrowingLimit;
    bool active;
public:
    LibraryAccount(int s = 0, std::size_t limit = 5)
        : studentId(s), borrowingLimit(limit), active(true) {
        if (s <= 0 || limit == 0) throw std::invalid_argument("Invalid library account");
    }
    bool borrowBook(int copyId) {
        if (!active || copyId <= 0 || borrowedCopyIds.size() >= borrowingLimit)
            return false;
        for (int id : borrowedCopyIds) if (id == copyId) return false;
        borrowedCopyIds.push_back(copyId);
        return true;
    }
    bool returnBook(int copyId) {
        for (auto it = borrowedCopyIds.begin(); it != borrowedCopyIds.end(); ++it) {
            if (*it == copyId) { borrowedCopyIds.erase(it); return true; }
        }
        return false;
    }
    void deactivate() { active = false; }
    void activate() { active = true; }
    std::size_t borrowedCount() const { return borrowedCopyIds.size(); }
    bool hasBorrowed(int copyId) const {
        for (int id : borrowedCopyIds) if (id == copyId) return true;
        return false;
    }
};

class Book {
private:
    std::string isbn;
    std::string title;
    std::string author;
    std::string category;
public:
    Book(const std::string& code = "", const std::string& t = "",
         const std::string& a = "", const std::string& c = "")
        : isbn(code), title(t), author(a), category(c) {
        if (code.empty() || t.empty() || a.empty())
            throw std::invalid_argument("Invalid book information");
    }
    bool matchesTitle(const std::string& query) const {
        return !query.empty() && title.find(query) != std::string::npos;
    }
    bool matchesAuthor(const std::string& query) const {
        return !query.empty() && author.find(query) != std::string::npos;
    }
    std::string getISBN() const { return isbn; }
    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    std::string getCategory() const { return category; }
};

class BookCopy {
private:
    int copyId;
    std::string isbn;
    bool available;
public:
    BookCopy(int id = 0, const std::string& code = "")
        : copyId(id), isbn(code), available(true) {
        if (id <= 0 || code.empty()) throw std::invalid_argument("Invalid book copy");
    }
    bool checkout() {
        if (!available) return false;
        available = false;
        return true;
    }
    bool checkin() {
        if (available) return false;
        available = true;
        return true;
    }
    bool isAvailable() const { return available; }
    int getCopyId() const { return copyId; }
    std::string getISBN() const { return isbn; }
};

class Loan {
private:
    int id;
    int copyId;
    int studentId;
    std::string dueDate;
    bool returned;
    std::string returnDate;
public:
    Loan(int i = 0, int copy = 0, int student = 0, const std::string& due = "")
        : id(i), copyId(copy), studentId(student), dueDate(due), returned(false) {
        if (i <= 0 || copy <= 0 || student <= 0 || due.empty())
            throw std::invalid_argument("Invalid loan");
    }
    bool returnBook(const std::string& date) {
        if (returned || date.empty()) return false;
        returnDate = date;
        returned = true;
        return true;
    }
    bool isOverdue(const std::string& currentDate) const {
        return !returned && !currentDate.empty() && currentDate > dueDate;
    }
    bool isReturned() const { return returned; }
    int getCopyId() const { return copyId; }
    int getStudentId() const { return studentId; }
};

class BookReservation {
private:
    int id;
    int studentId;
    std::string isbn;
    bool fulfilled;
    bool cancelled;
public:
    BookReservation(int i = 0, int s = 0, const std::string& code = "")
        : id(i), studentId(s), isbn(code), fulfilled(false), cancelled(false) {
        if (i <= 0 || s <= 0 || code.empty())
            throw std::invalid_argument("Invalid book reservation");
    }
    bool fulfill() {
        if (fulfilled || cancelled) return false;
        fulfilled = true;
        return true;
    }
    bool cancel() {
        if (fulfilled || cancelled) return false;
        cancelled = true;
        return true;
    }
    bool isActive() const { return !fulfilled && !cancelled; }
    int getStudentId() const { return studentId; }
    std::string getISBN() const { return isbn; }
};

class Notification {
private:
    int id;
    int recipientId;
    std::string message;
    bool read;
public:
    Notification(int i = 0, int recipient = 0, const std::string& text = "")
        : id(i), recipientId(recipient), message(text), read(false) {
        if (i <= 0 || recipient <= 0 || text.empty())
            throw std::invalid_argument("Invalid notification");
    }
    void markAsRead() { read = true; }
    void markAsUnread() { read = false; }
    bool isRead() const { return read; }
    bool isForStudent(int studentId) const { return recipientId == studentId; }
    std::string getMessage() const { return message; }
};

class StudentRequest {
private:
    int id;
    int studentId;
    std::string category;
    std::string description;
    std::string status;
    std::string response;
public:
    StudentRequest(int i = 0, int s = 0, const std::string& c = "",
                   const std::string& d = "")
        : id(i), studentId(s), category(c), description(d), status("Open") {
        if (i <= 0 || s <= 0 || c.empty() || d.empty())
            throw std::invalid_argument("Invalid student request");
    }
    void assignResponse(const std::string& text) {
        if (status != "Open" || text.empty())
            throw std::runtime_error("Cannot respond to this request");
        response = text;
        status = "Answered";
    }
    bool close() {
        if (status == "Closed") return false;
        status = "Closed";
        return true;
    }
    bool isOpen() const { return status == "Open"; }
    std::string getStatus() const { return status; }
    std::string getResponse() const { return response; }
    int getStudentId() const { return studentId; }
};


// ==================== BATCH 5: ADMINISTRATION AND MANAGEMENT ====================

class Registrar {
private:
    int employeeId;
    std::string name;
    bool authorized;
public:
    Registrar(int id = 0, const std::string& n = "")
        : employeeId(id), name(n), authorized(true) {
        if (id <= 0 || n.empty()) throw std::invalid_argument("Invalid registrar");
    }
    void revokeAuthorization() { authorized = false; }
    void grantAuthorization() { authorized = true; }
    bool canModifyRecords() const { return authorized; }
    bool verifyStudentId(int id) const { return authorized && id > 0; }
    std::string getName() const { return name; }
};

class StudentInformationSystem {
private:
    std::vector<int> studentIds;
    std::vector<int> courseIds;
    bool operational;
public:
    StudentInformationSystem() : operational(true) {}
    bool registerStudent(int id) {
        if (!operational || id <= 0) return false;
        for (int existing : studentIds) if (existing == id) return false;
        studentIds.push_back(id);
        return true;
    }
    bool addCourse(int id) {
        if (!operational || id <= 0) return false;
        for (int existing : courseIds) if (existing == id) return false;
        courseIds.push_back(id);
        return true;
    }
    bool studentExists(int id) const {
        for (int value : studentIds) if (value == id) return true;
        return false;
    }
    bool courseExists(int id) const {
        for (int value : courseIds) if (value == id) return true;
        return false;
    }
    void shutDown() { operational = false; }
    void startUp() { operational = true; }
    std::size_t studentCount() const { return studentIds.size(); }
    std::size_t courseCount() const { return courseIds.size(); }
};

class ReportGenerator {
private:
    std::string institutionName;
    std::string lastReport;
    int reportsGenerated;
public:
    explicit ReportGenerator(const std::string& name = "University")
        : institutionName(name), reportsGenerated(0) {
        if (name.empty()) throw std::invalid_argument("Institution name is required");
    }
    std::string generateStudentReport(int studentId, const std::string& name) {
        if (studentId <= 0 || name.empty()) throw std::invalid_argument("Invalid student data");
        lastReport = institutionName + " | Student: " + name +
                     " | ID: " + std::to_string(studentId);
        ++reportsGenerated;
        return lastReport;
    }
    std::string generateCourseReport(int courseId, const std::string& title) {
        if (courseId <= 0 || title.empty()) throw std::invalid_argument("Invalid course data");
        lastReport = institutionName + " | Course: " + title +
                     " | ID: " + std::to_string(courseId);
        ++reportsGenerated;
        return lastReport;
    }
    int getReportsGenerated() const { return reportsGenerated; }
    std::string getLastReport() const { return lastReport; }
};

class AuditLog {
private:
    std::vector<std::string> entries;
public:
    bool record(const std::string& action) {
        if (action.empty()) return false;
        entries.push_back(action);
        return true;
    }
    bool contains(const std::string& action) const {
        for (const auto& entry : entries) if (entry == action) return true;
        return false;
    }
    std::size_t entryCount() const { return entries.size(); }
    void clear() { entries.clear(); }
    std::string latestEntry() const {
        return entries.empty() ? "" : entries.back();
    }
};

class DataImportService {
private:
    int importedRecords;
    int rejectedRecords;
    bool active;
public:
    DataImportService() : importedRecords(0), rejectedRecords(0), active(true) {}
    bool importRecord(const std::string& record) {
        if (!active) return false;
        if (record.empty()) { ++rejectedRecords; return false; }
        ++importedRecords;
        return true;
    }
    void deactivate() { active = false; }
    void activate() { active = true; }
    int getImportedCount() const { return importedRecords; }
    int getRejectedCount() const { return rejectedRecords; }
    void resetCounters() { importedRecords = 0; rejectedRecords = 0; }
};

class BackupManager {
private:
    std::string backupLocation;
    int backupCount;
    bool backupAvailable;
public:
    explicit BackupManager(const std::string& location = "backups")
        : backupLocation(location), backupCount(0), backupAvailable(false) {
        if (location.empty()) throw std::invalid_argument("Backup location is required");
    }
    bool createBackup() {
        ++backupCount;
        backupAvailable = true;
        return true;
    }
    bool restoreBackup() const { return backupAvailable; }
    void setBackupLocation(const std::string& location) {
        if (location.empty()) throw std::invalid_argument("Invalid backup location");
        backupLocation = location;
    }
    int getBackupCount() const { return backupCount; }
    std::string getBackupLocation() const { return backupLocation; }
};

class GraduationAudit {
private:
    int studentId;
    int requiredCredits;
    int completedCredits;
    bool requirementsMet;
public:
    GraduationAudit(int student = 0, int required = 120)
        : studentId(student), requiredCredits(required),
          completedCredits(0), requirementsMet(false) {
        if (student <= 0 || required <= 0) throw std::invalid_argument("Invalid graduation audit");
    }
    void addCompletedCredits(int credits) {
        if (credits <= 0) throw std::invalid_argument("Credits must be positive");
        completedCredits += credits;
        requirementsMet = completedCredits >= requiredCredits;
    }
    bool isEligibleToGraduate() const { return requirementsMet; }
    int getRemainingCredits() const {
        return completedCredits >= requiredCredits ? 0 : requiredCredits - completedCredits;
    }
    void changeRequiredCredits(int credits) {
        if (credits <= 0) throw std::invalid_argument("Invalid credit requirement");
        requiredCredits = credits;
        requirementsMet = completedCredits >= requiredCredits;
    }
    int getStudentId() const { return studentId; }
};

class CourseWaitlist {
private:
    int courseId;
    std::vector<int> studentIds;
    std::size_t capacity;
public:
    CourseWaitlist(int course = 0, std::size_t maxSize = 20)
        : courseId(course), capacity(maxSize) {
        if (course <= 0 || maxSize == 0) throw std::invalid_argument("Invalid waitlist");
    }
    bool addStudent(int studentId) {
        if (studentId <= 0 || studentIds.size() >= capacity) return false;
        for (int id : studentIds) if (id == studentId) return false;
        studentIds.push_back(studentId);
        return true;
    }
    bool removeStudent(int studentId) {
        for (auto it = studentIds.begin(); it != studentIds.end(); ++it) {
            if (*it == studentId) { studentIds.erase(it); return true; }
        }
        return false;
    }
    int nextStudent() const { return studentIds.empty() ? -1 : studentIds.front(); }
    std::size_t size() const { return studentIds.size(); }
    bool isFull() const { return studentIds.size() >= capacity; }
    int getCourseId() const { return courseId; }
};

class Certificate {
private:
    int id;
    int studentId;
    std::string title;
    std::string issueDate;
    bool revoked;
public:
    Certificate(int i = 0, int student = 0, const std::string& t = "",
                const std::string& date = "")
        : id(i), studentId(student), title(t), issueDate(date), revoked(false) {
        if (i <= 0 || student <= 0 || t.empty() || date.empty())
            throw std::invalid_argument("Invalid certificate");
    }
    void revoke() { revoked = true; }
    bool isValid() const { return !revoked; }
    bool belongsToStudent(int id) const { return studentId == id; }
    std::string getTitle() const { return title; }
    std::string getIssueDate() const { return issueDate; }
};

class AcademicCalendar {
private:
    std::vector<std::string> eventNames;
    std::vector<std::string> eventDates;
public:
    bool addEvent(const std::string& name, const std::string& date) {
        if (name.empty() || date.empty()) return false;
        for (std::size_t i = 0; i < eventNames.size(); ++i)
            if (eventNames[i] == name || eventDates[i] == date) return false;
        eventNames.push_back(name);
        eventDates.push_back(date);
        return true;
    }
    bool removeEvent(const std::string& name) {
        for (std::size_t i = 0; i < eventNames.size(); ++i) {
            if (eventNames[i] == name) {
                eventNames.erase(eventNames.begin() + i);
                eventDates.erase(eventDates.begin() + i);
                return true;
            }
        }
        return false;
    }
    bool hasEventOn(const std::string& date) const {
        for (const auto& value : eventDates) if (value == date) return true;
        return false;
    }
    std::size_t eventCount() const { return eventNames.size(); }
};

class DocumentRecord {
private:
    int id;
    int studentId;
    std::string documentType;
    std::string fileName;
    bool verified;
public:
    DocumentRecord(int i = 0, int student = 0, const std::string& type = "",
                   const std::string& file = "")
        : id(i), studentId(student), documentType(type), fileName(file), verified(false) {
        if (i <= 0 || student <= 0 || type.empty() || file.empty())
            throw std::invalid_argument("Invalid document record");
    }
    bool verify() {
        if (verified) return false;
        verified = true;
        return true;
    }
    void unverify() { verified = false; }
    bool isVerified() const { return verified; }
    bool belongsToStudent(int id) const { return studentId == id; }
    std::string getDocumentType() const { return documentType; }
};

class AttendanceSummary {
private:
    int studentId;
    int totalClasses;
    int attendedClasses;
public:
    explicit AttendanceSummary(int student = 0)
        : studentId(student), totalClasses(0), attendedClasses(0) {
        if (student <= 0) throw std::invalid_argument("Invalid student ID");
    }
    void recordClass(bool attended) {
        ++totalClasses;
        if (attended) ++attendedClasses;
    }
    double attendancePercentage() const {
        return totalClasses == 0 ? 0.0 :
            100.0 * attendedClasses / totalClasses;
    }
    int getAbsences() const { return totalClasses - attendedClasses; }
    int getTotalClasses() const { return totalClasses; }
    int getStudentId() const { return studentId; }
};

class SystemConfiguration {
private:
    std::string institutionName;
    int maximumCourseCapacity;
    bool registrationOpen;
public:
    SystemConfiguration(const std::string& name = "University", int capacity = 40)
        : institutionName(name), maximumCourseCapacity(capacity), registrationOpen(true) {
        if (name.empty() || capacity <= 0)
            throw std::invalid_argument("Invalid system configuration");
    }
    void setMaximumCourseCapacity(int capacity) {
        if (capacity <= 0) throw std::invalid_argument("Capacity must be positive");
        maximumCourseCapacity = capacity;
    }
    void openRegistration() { registrationOpen = true; }
    void closeRegistration() { registrationOpen = false; }
    bool isRegistrationOpen() const { return registrationOpen; }
    int getMaximumCourseCapacity() const { return maximumCourseCapacity; }
    std::string getInstitutionName() const { return institutionName; }
};

// ==================== CUSTOM EXCEPTIONS ====================

class StudentNotFoundException : public std::runtime_error {
public: explicit StudentNotFoundException(const std::string& m = "Student not found") : std::runtime_error(m) {}
};
class CourseNotFoundException : public std::runtime_error {
public: explicit CourseNotFoundException(const std::string& m = "Course not found") : std::runtime_error(m) {}
};
class EnrollmentException : public std::runtime_error {
public: explicit EnrollmentException(const std::string& m = "Enrollment failed") : std::runtime_error(m) {}
};
class DuplicateStudentException : public std::runtime_error {
public: explicit DuplicateStudentException(const std::string& m = "Student already exists") : std::runtime_error(m) {}
};
class InvalidGradeException : public std::runtime_error {
public: explicit InvalidGradeException(const std::string& m = "Invalid grade") : std::runtime_error(m) {}
};
class PaymentException : public std::runtime_error {
public: explicit PaymentException(const std::string& m = "Payment failed") : std::runtime_error(m) {}
};
class InsufficientCreditsException : public std::runtime_error {
public: explicit InsufficientCreditsException(const std::string& m = "Insufficient credits") : std::runtime_error(m) {}
};
class ScheduleConflictException : public std::runtime_error {
public: explicit ScheduleConflictException(const std::string& m = "Schedule conflict") : std::runtime_error(m) {}
};
class LibraryAccountException : public std::runtime_error {
public: explicit LibraryAccountException(const std::string& m = "Library account error") : std::runtime_error(m) {}
};
class BookUnavailableException : public std::runtime_error {
public: explicit BookUnavailableException(const std::string& m = "Book unavailable") : std::runtime_error(m) {}
};
class ScholarshipException : public std::runtime_error {
public: explicit ScholarshipException(const std::string& m = "Scholarship error") : std::runtime_error(m) {}
};
class UnauthorizedAccessException : public std::runtime_error {
public: explicit UnauthorizedAccessException(const std::string& m = "Unauthorized access") : std::runtime_error(m) {}
};
class InvalidDocumentException : public std::runtime_error {
public: explicit InvalidDocumentException(const std::string& m = "Invalid document") : std::runtime_error(m) {}
};
class GraduationRequirementsException : public std::runtime_error {
public: explicit GraduationRequirementsException(const std::string& m = "Graduation requirements not met") : std::runtime_error(m) {}
};
class DuplicateCourseException : public std::runtime_error {
public: explicit DuplicateCourseException(const std::string& m = "Course already exists") : std::runtime_error(m) {}
};


// ==================== BATCH 6: ADDITIONAL RECORDS ====================

class CoursePrerequisite {
private:
    int courseId = 0;
    int prerequisiteCourseId = 0;
    int minimumGrade = 50;
    bool mandatory = true;
    std::string description = "Required prerequisite";
public:
    CoursePrerequisite(int course, int prerequisite, int grade = 50)
        : courseId(course), prerequisiteCourseId(prerequisite), minimumGrade(grade) {
        if (course <= 0 || prerequisite <= 0 || course == prerequisite ||
            grade < 0 || grade > 100)
            throw std::invalid_argument("Invalid prerequisite");
    }
    bool isSatisfied(int achievedGrade) const {
        return achievedGrade >= minimumGrade;
    }
    void makeOptional() { mandatory = false; }
    bool isMandatory() const { return mandatory; }
    int getCourseId() const { return courseId; }
    int getPrerequisiteCourseId() const { return prerequisiteCourseId; }
};

class DegreeRequirement {
private:
    int id = 0;
    std::string name;
    int requiredCredits = 0;
    int completedCredits = 0;
    bool active = true;
public:
    DegreeRequirement(int i, const std::string& n, int credits)
        : id(i), name(n), requiredCredits(credits) {
        if (i <= 0 || n.empty() || credits <= 0)
            throw std::invalid_argument("Invalid degree requirement");
    }
    void addCredits(int credits) {
        if (credits <= 0) throw std::invalid_argument("Credits must be positive");
        completedCredits += credits;
    }
    bool isComplete() const { return completedCredits >= requiredCredits; }
    int remainingCredits() const {
        return completedCredits >= requiredCredits ? 0 : requiredCredits - completedCredits;
    }
    void deactivate() { active = false; }
    bool isActive() const { return active; }
};

class AcademicHold {
private:
    int id = 0;
    int studentId = 0;
    std::string reason;
    std::string dateCreated;
    bool resolved = false;
public:
    AcademicHold(int i, int student, const std::string& why, const std::string& date)
        : id(i), studentId(student), reason(why), dateCreated(date) {
        if (i <= 0 || student <= 0 || why.empty() || date.empty())
            throw std::invalid_argument("Invalid academic hold");
    }
    bool resolve() {
        if (resolved) return false;
        resolved = true;
        return true;
    }
    bool blocksRegistration() const { return !resolved; }
    bool belongsTo(int student) const { return studentId == student; }
    std::string getReason() const { return reason; }
    std::string getDateCreated() const { return dateCreated; }
};

class FeeInstallment {
private:
    int id = 0;
    int invoiceId = 0;
    double amount = 0;
    double paidAmount = 0;
    std::string dueDate;
public:
    FeeInstallment(int i, int invoice, double value, const std::string& due)
        : id(i), invoiceId(invoice), amount(value), dueDate(due) {
        if (i <= 0 || invoice <= 0 || value <= 0 || due.empty())
            throw std::invalid_argument("Invalid installment");
    }
    bool pay(double value) {
        if (value <= 0 || value > remainingAmount()) return false;
        paidAmount += value;
        return true;
    }
    double remainingAmount() const { return amount - paidAmount; }
    bool isPaid() const { return remainingAmount() == 0; }
    bool isOverdue(const std::string& date) const {
        return !isPaid() && date > dueDate;
    }
    int getInvoiceId() const { return invoiceId; }
};

class LibraryFine {
private:
    int id = 0;
    int studentId = 0;
    int loanId = 0;
    double amount = 0;
    bool paid = false;
public:
    LibraryFine(int i, int student, int loan, double value)
        : id(i), studentId(student), loanId(loan), amount(value) {
        if (i <= 0 || student <= 0 || loan <= 0 || value <= 0)
            throw std::invalid_argument("Invalid library fine");
    }
    bool pay() {
        if (paid) return false;
        paid = true;
        return true;
    }
    bool isPaid() const { return paid; }
    bool belongsToStudent(int student) const { return studentId == student; }
    double getAmount() const { return amount; }
    int getLoanId() const { return loanId; }
};

class RoomAllocation {
private:
    int id = 0;
    int classroomId = 0;
    int courseSectionId = 0;
    std::string date;
    std::string timeSlot;
public:
    RoomAllocation(int i, int room, int section,
                   const std::string& d, const std::string& time)
        : id(i), classroomId(room), courseSectionId(section), date(d), timeSlot(time) {
        if (i <= 0 || room <= 0 || section <= 0 || d.empty() || time.empty())
            throw std::invalid_argument("Invalid room allocation");
    }
    bool conflictsWith(const RoomAllocation& other) const {
        return classroomId == other.classroomId &&
               date == other.date && timeSlot == other.timeSlot;
    }
    bool isForSection(int section) const { return courseSectionId == section; }
    int getClassroomId() const { return classroomId; }
    std::string getDate() const { return date; }
    std::string getTimeSlot() const { return timeSlot; }
};

class AdvisingPlan {
private:
    int id = 0;
    int studentId = 0;
    int advisorId = 0;
    std::vector<int> recommendedCourseIds;
    bool approved = false;
public:
    AdvisingPlan(int i, int student, int advisor)
        : id(i), studentId(student), advisorId(advisor) {
        if (i <= 0 || student <= 0 || advisor <= 0)
            throw std::invalid_argument("Invalid advising plan");
    }
    bool addRecommendedCourse(int courseId) {
        if (courseId <= 0 || approved) return false;
        for (int existing : recommendedCourseIds)
            if (existing == courseId) return false;
        recommendedCourseIds.push_back(courseId);
        return true;
    }
    bool approve() {
        if (approved || recommendedCourseIds.empty()) return false;
        approved = true;
        return true;
    }
    bool isApproved() const { return approved; }
    std::size_t courseCount() const { return recommendedCourseIds.size(); }
    bool recommends(int courseId) const {
        for (int id : recommendedCourseIds) if (id == courseId) return true;
        return false;
    }
};

class StudentStatusHistory {
private:
    int studentId = 0;
    std::vector<std::string> statuses;
    std::vector<std::string> dates;
    std::string currentStatus = "Active";
    bool archived = false;
public:
    explicit StudentStatusHistory(int student) : studentId(student) {
        if (student <= 0) throw std::invalid_argument("Invalid student ID");
    }
    bool changeStatus(const std::string& status, const std::string& date) {
        if (archived || status.empty() || date.empty()) return false;
        statuses.push_back(currentStatus);
        dates.push_back(date);
        currentStatus = status;
        return true;
    }
    void archive() { archived = true; }
    bool isArchived() const { return archived; }
    std::string getCurrentStatus() const { return currentStatus; }
    std::size_t historyCount() const { return statuses.size(); }
};

#endif


