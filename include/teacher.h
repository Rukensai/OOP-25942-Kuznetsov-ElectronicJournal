#pragma once
#include "person.h"
#include "student.h"
#include "subject.h"
#include "grade.h"
#include <set>
#include <string>

namespace journal {

class Teacher : public Person {
private:
    std::string department_;
    std::set<int> subject_ids_;

public:
    Teacher(int id, const std::string& name, const std::string& surname, const std::string& department);
    ~Teacher() override;

    std::string get_info() const override;

    void assign_subject(int subject_id);
    bool teaches(int subject_id) const;
    const std::set<int>& get_subject_ids() const;
    const std::string& get_department() const;

    void assign_grade(Student& student, int subject_id, int value, 
                      const std::string& date, GradeType type, const std::string& comment = "");
};

} 