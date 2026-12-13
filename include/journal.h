#pragma once
#include "i_journal_repository.h"
#include "student.h"
#include "subject.h"
#include <vector>
#include <string>

namespace journal {

class Journal {
private:
    IJournalRepository& repo_;
    std::vector<Student> students_;
    std::vector<Subject> subjects_;

public:
    explicit Journal(IJournalRepository& repo);

    void load_data();

    const std::vector<Student>& get_students() const { return students_; }
    const std::vector<Subject>& get_subjects() const { return subjects_; }

    void print_all_students() const;
    void print_all_subjects() const;

    void print_statement(int subject_id) const;
    void print_student_record(int student_id) const;
    void print_group_summary() const;

private:
    const Student* find_student(int student_id) const;
    const Subject* find_subject(int subject_id) const;
};

}