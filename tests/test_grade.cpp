#include "grade.h"
#include <gtest/gtest.h>
#include <stdexcept>

TEST(GradeTest, ValidGradeCreation) {
    journal::Grade grade(5, "2026-12-01", journal::GradeType::CURRENT, "Отлично");
    EXPECT_EQ(5, grade.getValue());
    EXPECT_EQ("2026-12-01", grade.getDate());
    EXPECT_EQ(journal::GradeType::CURRENT, grade.getType());
    EXPECT_EQ("Отлично", grade.getComment());
}

TEST(GradeTest, InvalidGradeTooLow) {
    EXPECT_THROW(journal::Grade(1, "2026-12-01", journal::GradeType::CURRENT), journal::InvalidGradeException);
}

TEST(GradeTest, InvalidGradeTooHigh) {
    EXPECT_THROW(journal::Grade(6, "2026-12-01", journal::GradeType::CURRENT), journal::InvalidGradeException);
}

TEST(GradeTest, BoundaryValues) {
    EXPECT_NO_THROW(journal::Grade(2, "2026-12-01", journal::GradeType::CURRENT));
    EXPECT_NO_THROW(journal::Grade(5, "2026-12-01", journal::GradeType::CURRENT));
}

TEST(GradeTest, GradeWithoutComment) {
    journal::Grade grade(4, "2026-12-01", journal::GradeType::KR);
    EXPECT_EQ(4, grade.getValue());
    EXPECT_TRUE(grade.getComment().empty());
}

TEST(GradeTest, GradeTypeToString) {
    EXPECT_EQ("Текущая", journal::gradeTypeToString(journal::GradeType::CURRENT));
    EXPECT_EQ("КР", journal::gradeTypeToString(journal::GradeType::KR));
    EXPECT_EQ("Итог", journal::gradeTypeToString(journal::GradeType::FINAL));
}