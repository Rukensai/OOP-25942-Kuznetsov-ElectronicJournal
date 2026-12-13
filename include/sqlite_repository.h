#pragma once
#include "i_journal_repository.h"
#include "db_manager.h"
#include <vector>
#include <string>

namespace journal {

class SqliteRepository : public IJournalRepository {
private:
    DatabaseConnection db_;

public:
    explicit SqliteRepository(const std::string& db_path);
    
    void initialize_schema() override;
    void save_subject(const Subject& s) override;
    void save_student(const Student& s) override;
    void save_grade(int student_id, int subject_id, int value, 
                    const std::string& date, GradeType type, const std::string& comment = "") override;
    void save_attendance(int student_id, int subject_id, const std::string& date, 
                         LessonType type, AttendanceStatus status) override;
    std::vector<Subject> load_subjects() override;
    std::vector<Student> load_students() override;
    void delete_student(int student_id) override;
    int count_subjects() override;
};

} 