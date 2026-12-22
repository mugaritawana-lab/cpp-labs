#include "StudentInformationSystem.h"
#include <gtest/gtest.h>

TEST(StudentTest, CreatesStudentSuccessfully) {
    Student student(1, "John", "Smith", "john@example.com");

    EXPECT_EQ(student.getId(), 1);
    EXPECT_EQ(student.getFullName(), "John Smith");
    EXPECT_EQ(student.getEmail(), "john@example.com");
}

TEST(StudentTest, RejectsInvalidId) {
    EXPECT_THROW(
        Student(0, "John", "Smith", "john@example.com"),
        std::invalid_argument
    );
}

TEST(StudentTest, UpdatesEmail) {
    Student student(1, "John", "Smith", "john@example.com");

    student.updateEmail("new@example.com");

    EXPECT_EQ(student.getEmail(), "new@example.com");
}

// ==================== BATCH 7: ADDITIONAL GOOGLE TESTS ====================

TEST(CoursePrerequisiteTest, ChecksMinimumGrade) {
    CoursePrerequisite prerequisite(10, 5, 60);
    EXPECT_TRUE(prerequisite.isSatisfied(60));
    EXPECT_FALSE(prerequisite.isSatisfied(59));
}

TEST(CoursePrerequisiteTest, CanBecomeOptional) {
    CoursePrerequisite prerequisite(10, 5);
    prerequisite.makeOptional();
    EXPECT_FALSE(prerequisite.isMandatory());
}

TEST(DegreeRequirementTest, TracksCompletedCredits) {
    DegreeRequirement requirement(1, "Core Courses", 30);
    requirement.addCredits(20);
    EXPECT_FALSE(requirement.isComplete());
    EXPECT_EQ(requirement.remainingCredits(), 10);
    requirement.addCredits(10);
    EXPECT_TRUE(requirement.isComplete());
}

TEST(DegreeRequirementTest, RejectsInvalidCredits) {
    DegreeRequirement requirement(1, "Core Courses", 30);
    EXPECT_THROW(requirement.addCredits(0), std::invalid_argument);
}

TEST(AcademicHoldTest, BlocksRegistrationUntilResolved) {
    AcademicHold hold(1, 100, "Missing documents", "2026-12-22");
    EXPECT_TRUE(hold.blocksRegistration());
    EXPECT_TRUE(hold.resolve());
    EXPECT_FALSE(hold.blocksRegistration());
    EXPECT_FALSE(hold.resolve());
}

TEST(AcademicHoldTest, IdentifiesStudent) {
    AcademicHold hold(1, 100, "Missing documents", "2026-12-22");
    EXPECT_TRUE(hold.belongsTo(100));
    EXPECT_FALSE(hold.belongsTo(101));
}

TEST(FeeInstallmentTest, TracksPartialAndFullPayment) {
    FeeInstallment installment(1, 10, 500.0, "2027-01-15");
    EXPECT_TRUE(installment.pay(200.0));
    EXPECT_DOUBLE_EQ(installment.remainingAmount(), 300.0);
    EXPECT_FALSE(installment.isPaid());
    EXPECT_TRUE(installment.pay(300.0));
    EXPECT_TRUE(installment.isPaid());
}

TEST(FeeInstallmentTest, RejectsExcessPayment) {
    FeeInstallment installment(1, 10, 500.0, "2027-01-15");
    EXPECT_FALSE(installment.pay(600.0));
}

TEST(LibraryFineTest, MarksFineAsPaid) {
    LibraryFine fine(1, 100, 50, 25.0);
    EXPECT_FALSE(fine.isPaid());
    EXPECT_TRUE(fine.pay());
    EXPECT_TRUE(fine.isPaid());
    EXPECT_FALSE(fine.pay());
}

TEST(LibraryFineTest, IdentifiesStudent) {
    LibraryFine fine(1, 100, 50, 25.0);
    EXPECT_TRUE(fine.belongsToStudent(100));
    EXPECT_FALSE(fine.belongsToStudent(200));
}

TEST(RoomAllocationTest, DetectsRoomTimeConflict) {
    RoomAllocation first(1, 10, 20, "2027-01-10", "09:00");
    RoomAllocation second(2, 10, 30, "2027-01-10", "09:00");
    RoomAllocation third(3, 11, 30, "2027-01-10", "09:00");
    EXPECT_TRUE(first.conflictsWith(second));
    EXPECT_FALSE(first.conflictsWith(third));
}

TEST(AdvisingPlanTest, AddsAndApprovesCourses) {
    AdvisingPlan plan(1, 100, 200);
    EXPECT_TRUE(plan.addRecommendedCourse(10));
    EXPECT_FALSE(plan.addRecommendedCourse(10));
    EXPECT_TRUE(plan.recommends(10));
    EXPECT_TRUE(plan.approve());
    EXPECT_TRUE(plan.isApproved());
    EXPECT_FALSE(plan.addRecommendedCourse(11));
}

TEST(AdvisingPlanTest, CannotApproveEmptyPlan) {
    AdvisingPlan plan(1, 100, 200);
    EXPECT_FALSE(plan.approve());
}

TEST(StudentStatusHistoryTest, TracksStatusChanges) {
    StudentStatusHistory history(100);
    EXPECT_TRUE(history.changeStatus("Suspended", "2026-12-22"));
    EXPECT_EQ(history.getCurrentStatus(), "Suspended");
    EXPECT_EQ(history.historyCount(), 1);
}

TEST(StudentStatusHistoryTest, CannotChangeArchivedHistory) {
    StudentStatusHistory history(100);
    history.archive();
    EXPECT_TRUE(history.isArchived());
    EXPECT_FALSE(history.changeStatus("Graduated", "2027-06-01"));
}


// ============================================================
// Coverage Batch 8 - Student, Course, CourseSection, Grade,
// and StudentInformationSystem
// ============================================================

TEST(StudentCoverageTest, UpdatesEmailSuccessfully) {
    Student student(1, "Alice", "Johnson", "alice@example.com");
    student.updateEmail("alice.new@example.com");

    EXPECT_EQ(student.getEmail(), "alice.new@example.com");
    EXPECT_TRUE(student.hasValidEmail());
}

TEST(StudentCoverageTest, RejectsInvalidEmailUpdate) {
    Student student(1, "Alice", "Johnson", "alice@example.com");

    EXPECT_THROW(student.updateEmail("invalid-email"),
                 std::invalid_argument);
    EXPECT_THROW(student.updateEmail(""),
                 std::invalid_argument);
}

TEST(StudentCoverageTest, DetectsInvalidInitialEmail) {
    Student student(2, "Bob", "Smith", "invalid-email");

    EXPECT_FALSE(student.hasValidEmail());
}

TEST(CourseCoverageTest, AddsAndFindsPrerequisites) {
    Course course(1, 1, "CS201", "Advanced Programming", 5);

    course.addPrerequisite("CS101");

    EXPECT_TRUE(course.hasPrerequisite("CS101"));
    EXPECT_FALSE(course.hasPrerequisite("MATH101"));
}

TEST(CourseCoverageTest, DoesNotAddDuplicatePrerequisites) {
    Course course(1, 1, "CS201", "Advanced Programming", 5);

    course.addPrerequisite("CS101");
    course.addPrerequisite("CS101");

    EXPECT_TRUE(course.hasPrerequisite("CS101"));
}

TEST(CourseCoverageTest, RejectsEmptyPrerequisite) {
    Course course(1, 1, "CS201", "Advanced Programming", 5);

    EXPECT_THROW(course.addPrerequisite(""),
                 std::invalid_argument);
}

TEST(CourseCoverageTest, ChecksPrerequisiteEligibility) {
    Course course(1, 1, "CS301", "Software Engineering", 5);
    course.addPrerequisite("CS101");
    course.addPrerequisite("CS201");

    EXPECT_FALSE(course.isEligible({"CS101"}));
    EXPECT_TRUE(course.isEligible({"CS101", "CS201"}));
}

TEST(CourseSectionCoverageTest, EnrollsAndRemovesStudents) {
    CourseSection section(1, 10, 2);

    EXPECT_TRUE(section.enrollStudent(100));
    EXPECT_TRUE(section.containsStudent(100));
    EXPECT_EQ(section.enrollmentCount(), 1u);

    EXPECT_TRUE(section.removeStudent(100));
    EXPECT_FALSE(section.containsStudent(100));
    EXPECT_EQ(section.enrollmentCount(), 0u);
}

TEST(CourseSectionCoverageTest, RejectsInvalidAndDuplicateEnrollment) {
    CourseSection section(1, 10, 3);

    EXPECT_FALSE(section.enrollStudent(0));
    EXPECT_TRUE(section.enrollStudent(100));
    EXPECT_FALSE(section.enrollStudent(100));
}

TEST(CourseSectionCoverageTest, RejectsEnrollmentWhenFull) {
    CourseSection section(1, 10, 1);

    EXPECT_TRUE(section.enrollStudent(100));
    EXPECT_TRUE(section.isFull());
    EXPECT_FALSE(section.enrollStudent(101));
}

TEST(CourseSectionCoverageTest, HandlesRemovingUnknownStudent) {
    CourseSection section(1, 10, 3);

    EXPECT_FALSE(section.removeStudent(999));
}

TEST(CourseSectionCoverageTest, AssignsInstructor) {
    CourseSection section(1, 10, 3);

    section.assignInstructor(50);

    EXPECT_THROW(section.assignInstructor(0),
                 std::invalid_argument);
}

TEST(GradeCoverageTest, CalculatesAllLetterGradeBoundaries) {
    Grade grade(1, 100, 10);

    grade.recordScore(95);
    EXPECT_EQ(grade.getLetterGrade(), "A");

    grade.recordScore(85);
    EXPECT_EQ(grade.getLetterGrade(), "B");

    grade.recordScore(75);
    EXPECT_EQ(grade.getLetterGrade(), "C");

    grade.recordScore(65);
    EXPECT_EQ(grade.getLetterGrade(), "D");

    grade.recordScore(40);
    EXPECT_EQ(grade.getLetterGrade(), "F");
}

TEST(GradeCoverageTest, RejectsScoresOutsideAllowedRange) {
    Grade grade(1, 100, 10);

    EXPECT_THROW(grade.recordScore(-1),
                 std::invalid_argument);
    EXPECT_THROW(grade.recordScore(101),
                 std::invalid_argument);
}

TEST(GradeCoverageTest, ChecksPassingThresholdAndPercentage) {
    Grade grade(1, 100, 10, 50);

    grade.recordScore(40);

    EXPECT_DOUBLE_EQ(grade.percentage(), 80.0);
    EXPECT_FALSE(grade.isPassing());
    EXPECT_TRUE(grade.isPassing(40));

    grade.setFeedback("Good work");
}

TEST(StudentInformationSystemCoverageTest, RegistersStudents) {
    StudentInformationSystem system;

    EXPECT_TRUE(system.registerStudent(1));
    EXPECT_FALSE(system.registerStudent(1));
    EXPECT_FALSE(system.registerStudent(0));

    EXPECT_TRUE(system.studentExists(1));
    EXPECT_FALSE(system.studentExists(2));
    EXPECT_EQ(system.studentCount(), 1u);
}

TEST(StudentInformationSystemCoverageTest, AddsCourses) {
    StudentInformationSystem system;

    EXPECT_TRUE(system.addCourse(10));
    EXPECT_FALSE(system.addCourse(10));
    EXPECT_FALSE(system.addCourse(0));

    EXPECT_TRUE(system.courseExists(10));
    EXPECT_FALSE(system.courseExists(20));
    EXPECT_EQ(system.courseCount(), 1u);
}

TEST(StudentInformationSystemCoverageTest, RejectsOperationsWhenShutDown) {
    StudentInformationSystem system;

    system.shutDown();

    EXPECT_FALSE(system.registerStudent(1));
    EXPECT_FALSE(system.addCourse(10));

    system.startUp();

    EXPECT_TRUE(system.registerStudent(1));
    EXPECT_TRUE(system.addCourse(10));
}


// ============================================================
// Coverage Batch 9 - Constructor validation
// ============================================================

TEST(CourseSectionCoverageTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(CourseSection(0, 10, 5), std::invalid_argument);
    EXPECT_THROW(CourseSection(1, 0, 5), std::invalid_argument);
    EXPECT_THROW(CourseSection(1, 10, 0), std::invalid_argument);
}

TEST(CourseCoverageTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(Course(0, 1, "CS101", "Programming", 5),
                 std::invalid_argument);
    EXPECT_THROW(Course(1, 0, "CS101", "Programming", 5),
                 std::invalid_argument);
    EXPECT_THROW(Course(1, 1, "", "Programming", 5),
                 std::invalid_argument);
    EXPECT_THROW(Course(1, 1, "CS101", "", 5),
                 std::invalid_argument);
    EXPECT_THROW(Course(1, 1, "CS101", "Programming", 0),
                 std::invalid_argument);
}

TEST(CoursePrerequisiteTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(CoursePrerequisite(0, 5), std::invalid_argument);
    EXPECT_THROW(CoursePrerequisite(5, 0), std::invalid_argument);
    EXPECT_THROW(CoursePrerequisite(5, 5), std::invalid_argument);
    EXPECT_THROW(CoursePrerequisite(10, 5, 101), std::invalid_argument);
}

TEST(DegreeRequirementTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(DegreeRequirement(0, "Core", 30),
                 std::invalid_argument);
    EXPECT_THROW(DegreeRequirement(1, "", 30),
                 std::invalid_argument);
    EXPECT_THROW(DegreeRequirement(1, "Core", 0),
                 std::invalid_argument);
}

TEST(AcademicHoldTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(AcademicHold(0, 100, "Missing documents", "2026-12-22"),
                 std::invalid_argument);
    EXPECT_THROW(AcademicHold(1, 0, "Missing documents", "2026-12-22"),
                 std::invalid_argument);
    EXPECT_THROW(AcademicHold(1, 100, "", "2026-12-22"),
                 std::invalid_argument);
    EXPECT_THROW(AcademicHold(1, 100, "Missing documents", ""),
                 std::invalid_argument);
}

TEST(FeeInstallmentTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(FeeInstallment(0, 10, 500, "2027-01-15"),
                 std::invalid_argument);
    EXPECT_THROW(FeeInstallment(1, 0, 500, "2027-01-15"),
                 std::invalid_argument);
    EXPECT_THROW(FeeInstallment(1, 10, 0, "2027-01-15"),
                 std::invalid_argument);
    EXPECT_THROW(FeeInstallment(1, 10, 500, ""),
                 std::invalid_argument);
}

TEST(LibraryFineTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(LibraryFine(0, 100, 50, 25),
                 std::invalid_argument);
    EXPECT_THROW(LibraryFine(1, 0, 50, 25),
                 std::invalid_argument);
    EXPECT_THROW(LibraryFine(1, 100, 0, 25),
                 std::invalid_argument);
    EXPECT_THROW(LibraryFine(1, 100, 50, 0),
                 std::invalid_argument);
}

TEST(RoomAllocationTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(RoomAllocation(0, 10, 20, "2027-01-10", "09:00"),
                 std::invalid_argument);
    EXPECT_THROW(RoomAllocation(1, 0, 20, "2027-01-10", "09:00"),
                 std::invalid_argument);
    EXPECT_THROW(RoomAllocation(1, 10, 0, "2027-01-10", "09:00"),
                 std::invalid_argument);
    EXPECT_THROW(RoomAllocation(1, 10, 20, "", "09:00"),
                 std::invalid_argument);
    EXPECT_THROW(RoomAllocation(1, 10, 20, "2027-01-10", ""),
                 std::invalid_argument);
}

TEST(AdvisingPlanTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(AdvisingPlan(0, 100, 200), std::invalid_argument);
    EXPECT_THROW(AdvisingPlan(1, 0, 200), std::invalid_argument);
    EXPECT_THROW(AdvisingPlan(1, 100, 0), std::invalid_argument);
}

TEST(CourseCoverageTest, GetTitleReturnsCorrectTitle) {
    Course course(501, 1, "CS501", "Advanced Programming", 4);
    EXPECT_EQ(course.getTitle(), "Advanced Programming");
}

TEST(GradeCoverageTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(Grade(0, 1, 1), std::invalid_argument);
    EXPECT_THROW(Grade(1, 0, 1), std::invalid_argument);
    EXPECT_THROW(Grade(1, 1, 0), std::invalid_argument);
    EXPECT_THROW(Grade(1, 1, 1, 0), std::invalid_argument);
}

TEST(AdvisingPlanCoverageTest, ReturnsFalseForUnrecommendedCourse) {
    AdvisingPlan plan(501, 1, 10);

    ASSERT_TRUE(plan.addRecommendedCourse(101));

    EXPECT_FALSE(plan.recommends(999));
    EXPECT_TRUE(plan.recommends(101));
}