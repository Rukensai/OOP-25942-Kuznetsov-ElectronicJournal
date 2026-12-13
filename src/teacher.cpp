#include "teacher.h"
#include <stdexcept>

namespace journal {

Teacher::Teacher(int id, const std::string& name, const std::string& surname, const std::string& department)
    : Person(id, name, surname), department_(department) {
}

Teacher::~Teacher() {
}

std::string Teacher::get_info() const {
    return "Teacher: " + name_ + " " + surname_ + 
           ", department: " + department_ + 
           ", subjects: " + std::to_string(subject_ids_.size());
}

void Teacher::assign_subject(int subject_id) {
    subject_ids_.insert(subject_id);
}

bool Teacher::teaches(int subject_id) const {
    return subject_ids_.count(subject_id) > 0;
}

const std::set<int>& Teacher::get_subject_ids() const { return subject_ids_; }
const std::string& Teacher::get_department() const { return department_; }

void Teacher::assign_grade(Student& student, int subject_id, int value, 
                           const std::string& date, GradeType type, const std::string& comment) {
    if (!teaches(subject_id)) {
        throw std::runtime_error("Teacher does not teach subject ID: " + std::to_string(subject_id));
    }
    student.add_grade(subject_id, value, date, type, comment);
}

} 