#include "grade.h"

namespace journal {

Grade::Grade(int value, const std::string& date, GradeType type, const std::string& comment)
    : value_(value), date_(date), type_(type), comment_(comment) {
    if (value_ < 2 || value_ > 5) {
        throw InvalidGradeException(value_);
    }
}

std::ostream& operator<<(std::ostream& os, const Grade& grade) {
    os << "[" << grade.date_ << "] (" << gradeTypeToString(grade.type_) << ") " << grade.value_;
    if (!grade.comment_.empty()) {
        os << " (" << grade.comment_ << ")";
    }
    return os;
}

} 