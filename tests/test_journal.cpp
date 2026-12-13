#include "journal.h"
#include "sqlite_repository.h"
#include <gtest/gtest.h>
#include <fstream>

class JournalTest : public ::testing::Test {
protected:
    std::string db_path = "test_journal.db";
    journal::SqliteRepository* repo;
    journal::Journal* journal;

    void SetUp() override {
        std::remove(db_path.c_str());
        
        repo = new journal::SqliteRepository(db_path);
        repo->initialize_schema();
        
        journal::Subject math(1, "Математический анализ", 3);
        journal::Subject oop(2, "Основы ООП", 3);
        repo->save_subject(math);
        repo->save_subject(oop);

        journal::Student s1(1, "Михаил", "Ванечкин", "25943");
        s1.add_grade(1, 5, "2026-12-01", journal::GradeType::CURRENT, "Отлично");
        s1.add_grade(2, 4, "2026-12-02", journal::GradeType::FINAL, "Хорошо");
        s1.mark_attendance(1, "2026-12-01", journal::LessonType::LECTURE, journal::AttendanceStatus::PRESENT);
        s1.mark_attendance(1, "2026-12-02", journal::LessonType::LECTURE, journal::AttendanceStatus::PRESENT);
        repo->save_student(s1);
        repo->save_grade(1, 1, 5, "2026-12-01", journal::GradeType::CURRENT, "Отлично");
        repo->save_grade(1, 2, 4, "2026-12-02", journal::GradeType::FINAL, "Хорошо");
        repo->save_attendance(1, 1, "2026-12-01", journal::LessonType::LECTURE, journal::AttendanceStatus::PRESENT);
        repo->save_attendance(1, 1, "2026-12-02", journal::LessonType::LECTURE, journal::AttendanceStatus::PRESENT);

        journal::Student s2(2, "СИна", "Ливрова", "24901");
        s2.add_grade(1, 3, "2026-12-01", journal::GradeType::CURRENT, "Удовлетворительно");
        s2.add_grade(2, 2, "2026-12-02", journal::GradeType::FINAL, "Неудовлетворительно");
        s2.mark_attendance(1, "2026-12-01", journal::LessonType::LECTURE, journal::AttendanceStatus::ABSENT);
        s2.mark_attendance(1, "2026-12-02", journal::LessonType::LECTURE, journal::AttendanceStatus::ABSENT);
        repo->save_student(s2);
        repo->save_grade(2, 1, 3, "2026-12-01", journal::GradeType::CURRENT, "Удовлетворительно");
        repo->save_grade(2, 2, 2, "2026-12-02", journal::GradeType::FINAL, "Неудовлетворительно");
        repo->save_attendance(2, 1, "2026-12-01", journal::LessonType::LECTURE, journal::AttendanceStatus::ABSENT);
        repo->save_attendance(2, 1, "2026-12-02", journal::LessonType::LECTURE, journal::AttendanceStatus::ABSENT);

        journal = new journal::Journal(*repo);
        journal->load_data();
    }

    void TearDown() override {
        delete journal;
        delete repo;
        std::remove(db_path.c_str());
    }
};

TEST_F(JournalTest, DataLoading) {
    ASSERT_EQ(2u, journal->get_students().size());
    ASSERT_EQ(2u, journal->get_subjects().size());

    const journal::Student* s1 = nullptr;
    const journal::Student* s2 = nullptr;
    for (std::vector<journal::Student>::const_iterator it = journal->get_students().begin();
         it != journal->get_students().end(); ++it) {
        if (it->get_id() == 1) s1 = &(*it);
        if (it->get_id() == 2) s2 = &(*it);
    }
    ASSERT_NE(nullptr, s1);
    ASSERT_NE(nullptr, s2);

    EXPECT_DOUBLE_EQ(4.0, s1->get_average_grade());
    EXPECT_DOUBLE_EQ(2.0, s2->get_average_grade());

    EXPECT_EQ(100, s1->get_attendance_percentage(1));
    EXPECT_TRUE(s1->is_admitted(1));
    EXPECT_EQ(0, s2->get_attendance_percentage(1));
    EXPECT_FALSE(s2->is_admitted(1));
}

TEST_F(JournalTest, PrintStatementNonExistentSubject) {
    EXPECT_NO_THROW(journal->print_statement(999));
}

TEST_F(JournalTest, PrintStudentRecordNonExistent) {
    EXPECT_NO_THROW(journal->print_student_record(999));
}

TEST_F(JournalTest, PrintStatementExistingSubject) {
    EXPECT_NO_THROW(journal->print_statement(1));
}

TEST_F(JournalTest, PrintStudentRecordExisting) {
    EXPECT_NO_THROW(journal->print_student_record(1));
}

TEST_F(JournalTest, PrintGroupSummary) {
    EXPECT_NO_THROW(journal->print_group_summary());
}

TEST_F(JournalTest, FinalGradeOverwritesOnRetake) {
    repo->save_grade(2, 1, 4, "2026-12-05", journal::GradeType::CURRENT, "Досдача");
    repo->save_grade(2, 2, 4, "2026-12-10", journal::GradeType::FINAL, "Пересдача");

    journal->load_data();

    const journal::Student* s2 = nullptr;
    for (const auto& s : journal->get_students()) {
        if (s.get_id() == 2) {
            s2 = &s;
            break;
        }
    }
    ASSERT_NE(nullptr, s2);
    EXPECT_DOUBLE_EQ(4.0, s2->get_average_grade());
}