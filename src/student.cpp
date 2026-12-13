#include "student.h"
#include <numeric>
#include <algorithm>

namespace journal {

Student::Student(int id, const std::string& name, const std::string& surname, const std::string& group)
    : Person(id, name, surname), group_(group) {
}

std::string Student::get_info() const {
    return "ID: " + std::to_string(id_) + " | Student: " + name_ + " " + surname_ + 
           ", Group: " + group_ + 
           ", Avg Grade: " + std::to_string(get_average_grade());
}

void Student::add_grade(int subject_id, int value, const std::string& date, GradeType type, const std::string& comment) {
    Grade grade(value, date, type, comment);
    grades_[subject_id].push_back(grade);
}

double Student::get_average_grade() const {
    int total_grades = 0;
    int sum = 0;
    
    for (std::map<int, std::vector<Grade>>::const_iterator it = grades_.begin(); 
         it != grades_.end(); ++it) {
        const std::vector<Grade>& vec = it->second;
        for (std::vector<Grade>::const_iterator grade_it = vec.begin(); 
             grade_it != vec.end(); ++grade_it) {
            if (grade_it->getType() == GradeType::FINAL) {
                sum += grade_it->getValue();
                total_grades++;
            }
        }
    }

    if (total_grades == 0) return 0.0;
    return static_cast<double>(sum) / total_grades;
}

void Student::mark_attendance(int subject_id, const std::string& date, LessonType type, AttendanceStatus status) {
    attendance_[subject_id].emplace_back(date, type, status);
}

int Student::get_attendance_percentage(int subject_id) const {
    auto it = attendance_.find(subject_id);
    if (it == attendance_.end() || it->second.empty()) return 0;

    int total = it->second.size();
    int present = 0;
    for (std::vector<Attendance>::const_iterator att_it = it->second.begin(); 
         att_it != it->second.end(); ++att_it) {
        if (att_it->isPresent() || att_it->isExcused()) present++;
    }
    return (present * 100) / total;
}

bool Student::is_admitted(int subject_id) const {
    return get_attendance_percentage(subject_id) >= 70;
}

std::ostream& operator<<(std::ostream& os, const Student& s) {
    os << s.get_info();
    return os;
}

}