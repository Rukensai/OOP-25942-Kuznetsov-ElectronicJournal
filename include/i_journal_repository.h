#pragma once
#include <string>
#include <vector>
#include "student.h"
#include "subject.h"
#include "grade.h"

namespace journal {

class IJournalRepository {
public:
    virtual ~IJournalRepository() = default;
    virtual void initialize_schema() = 0;
    
    virtual void save_subject(const Subject& s) = 0;
    virtual void save_student(const Student& s) = 0;
    virtual void save_grade(int student_id, int subject_id, int value, 
                            const std::string& date, GradeType type, const std::string& comment = "") = 0;
    virtual void save_attendance(int student_id, int subject_id, const std::string& date, 
                                 LessonType type, AttendanceStatus status) = 0;
    virtual std::vector<Subject> load_subjects() = 0;
    virtual std::vector<Student> load_students() = 0;
    virtual void delete_student(int student_id) = 0;
    virtual int count_subjects() = 0;
};

}