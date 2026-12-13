#pragma once
#include <string>
#include <stdexcept>
#include <iostream>

namespace journal {

enum class GradeType {
    CURRENT,  // Текущая (семинар/лаба)
    KR,       // Контрольная работа
    FINAL     // Зачёт/Экзамен
};

inline std::string gradeTypeToString(GradeType type) {
    switch (type) {
        case GradeType::CURRENT: return "Текущая";
        case GradeType::KR:      return "КР";
        case GradeType::FINAL:   return "Итог";
    }
    return "Неизвестно";
}

class InvalidGradeException : public std::runtime_error {
public:
    explicit InvalidGradeException(int grade) 
        : std::runtime_error("Invalid grade: " + std::to_string(grade)) {}
};

class Grade {
private:
    int value_;
    std::string date_;
    GradeType type_;
    std::string comment_;

public:
    Grade(int value, const std::string& date, GradeType type, const std::string& comment = "");

    int getValue() const { return value_; }
    const std::string& getDate() const { return date_; }
    GradeType getType() const { return type_; }
    const std::string& getComment() const { return comment_; }

    friend std::ostream& operator<<(std::ostream& os, const Grade& grade);
};

} // namespace journal