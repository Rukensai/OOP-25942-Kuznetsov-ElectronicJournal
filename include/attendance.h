#pragma once
#include <string>

namespace journal {

enum class LessonType {
    LECTURE,
    SEMINAR,
    LAB
};

enum class AttendanceStatus {
    PRESENT,
    ABSENT,
    EXCUSED  // Уважительная причина
};

inline std::string lessonTypeToString(LessonType type) {
    switch (type) {
        case LessonType::LECTURE: return "Лекция";
        case LessonType::SEMINAR: return "Семинар";
        case LessonType::LAB:     return "Лабораторная";
    }
    return "Неизвестно";
}

inline std::string attendanceStatusToString(AttendanceStatus status) {
    switch (status) {
        case AttendanceStatus::PRESENT:  return "Был";
        case AttendanceStatus::ABSENT:   return "Не был";
        case AttendanceStatus::EXCUSED:  return "Уваж. причина";
    }
    return "Неизвестно";
}

class Attendance {
private:
    std::string date_;
    LessonType type_;
    AttendanceStatus status_;

public:
    Attendance(const std::string& date, LessonType type, AttendanceStatus status)
        : date_(date), type_(type), status_(status) {}

    const std::string& getDate() const { return date_; }
    LessonType getType() const { return type_; }
    AttendanceStatus getStatus() const { return status_; }
    bool isPresent() const { return status_ == AttendanceStatus::PRESENT; }
    bool isExcused() const { return status_ == AttendanceStatus::EXCUSED; }
};

} // namespace journal