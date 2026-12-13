#pragma once
#include "person.h"
#include "grade.h"
#include "attendance.h"
#include <vector>
#include <map>
#include <string>

namespace journal {

class Subject;

class Student : public Person {
private:
    std::string group_;
    std::map<int, std::vector<Grade>> grades_;
    std::map<int, std::vector<Attendance>> attendance_;

public:
    Student(int id, const std::string& name, const std::string& surname, const std::string& group);
    
    std::string get_info() const override; 
    
    void add_grade(int subject_id, int value, const std::string& date, GradeType type, const std::string& comment = "");
    double get_average_grade() const;
    
    void mark_attendance(int subject_id, const std::string& date, LessonType type, AttendanceStatus status);
    int get_attendance_percentage(int subject_id) const;
    bool is_admitted(int subject_id) const;
    
    const std::string& get_group() const { return group_; }
    const std::string& get_surname() const { return surname_; }
    const std::map<int, std::vector<Grade>>& get_grades() const { return grades_; }
    const std::map<int, std::vector<Attendance>>& get_attendance() const { return attendance_; }

    friend std::ostream& operator<<(std::ostream& os, const Student& s);
};

} 