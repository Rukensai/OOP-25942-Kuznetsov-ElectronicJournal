#include "student.h"
#include <gtest/gtest.h>
#include <stdexcept>

class StudentTest : public ::testing::Test {
protected:
    journal::Student student{1, "Кузя", "Лакомкин", "25942"};

    StudentTest() {
        student.add_grade(1, 5, "2026-12-01", journal::GradeType::CURRENT, "Отлично");
        student.add_grade(1, 3, "2026-12-02", journal::GradeType::KR, "Удовлетворительно");
        student.add_grade(2, 4, "2026-12-03", journal::GradeType::FINAL, "Хорошо");
    }
};

TEST_F(StudentTest, AverageGradeCalculation) {
    EXPECT_DOUBLE_EQ(4.0, student.get_average_grade());
}

TEST_F(StudentTest, StudentWithoutGrades) {
    journal::Student empty_student(2, "Петя", "Исчезаев", "24901");
    EXPECT_DOUBLE_EQ(0.0, empty_student.get_average_grade());
}

TEST_F(StudentTest, AddInvalidGrade) {
    EXPECT_THROW(student.add_grade(1, 1, "2026-12-01", journal::GradeType::CURRENT), journal::InvalidGradeException);
    EXPECT_THROW(student.add_grade(1, 6, "2026-12-01", journal::GradeType::CURRENT), journal::InvalidGradeException);
}

TEST_F(StudentTest, GetInfo) {
    std::string info = student.get_info();
    EXPECT_NE(std::string::npos, info.find("Кузя"));
    EXPECT_NE(std::string::npos, info.find("Лакомкин"));
    EXPECT_NE(std::string::npos, info.find("25942"));
}

TEST_F(StudentTest, Getters) {
    EXPECT_EQ(1, student.get_id());
    EXPECT_EQ("Кузя", student.get_name());
    EXPECT_EQ("Лакомкин", student.get_surname());
    EXPECT_EQ("25942", student.get_group());
}

TEST_F(StudentTest, Attendance) {
    student.mark_attendance(1, "2026-12-01", journal::LessonType::LECTURE, journal::AttendanceStatus::PRESENT);
    student.mark_attendance(1, "2026-12-02", journal::LessonType::LECTURE, journal::AttendanceStatus::ABSENT);
    student.mark_attendance(1, "2026-12-03", journal::LessonType::LECTURE, journal::AttendanceStatus::PRESENT);
    student.mark_attendance(1, "2026-12-04", journal::LessonType::LECTURE, journal::AttendanceStatus::PRESENT);
    
    EXPECT_EQ(75, student.get_attendance_percentage(1));
    EXPECT_TRUE(student.is_admitted(1));
}

TEST_F(StudentTest, NotAdmitted) {
    student.mark_attendance(1, "2026-12-01", journal::LessonType::LECTURE, journal::AttendanceStatus::ABSENT);
    student.mark_attendance(1, "2026-12-02", journal::LessonType::LECTURE, journal::AttendanceStatus::ABSENT);
    student.mark_attendance(1, "2026-12-03", journal::LessonType::LECTURE, journal::AttendanceStatus::ABSENT);
    
    EXPECT_EQ(0, student.get_attendance_percentage(1));
    EXPECT_FALSE(student.is_admitted(1));
}