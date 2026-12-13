#include "sqlite_repository.h"
#include "sqlite3.h"
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {

std::string controlFormToDb(journal::ControlForm f) {
    switch (f) {
        case journal::ControlForm::PASS: return "PASS";
        case journal::ControlForm::DIFF_PASS: return "DIFF_PASS";
        default: return "EXAM";
    }
}

journal::ControlForm dbToControlForm(const char* s) {
    if (s && std::string(s) == "PASS") return journal::ControlForm::PASS;
    if (s && std::string(s) == "DIFF_PASS") return journal::ControlForm::DIFF_PASS;
    return journal::ControlForm::EXAM;
}

std::string gradeTypeToDb(journal::GradeType t) {
    switch (t) {
        case journal::GradeType::KR: return "KR";
        case journal::GradeType::FINAL: return "FINAL";
        default: return "CURRENT";
    }
}

journal::GradeType dbToGradeType(const char* s) {
    if (s && std::string(s) == "KR") return journal::GradeType::KR;
    if (s && std::string(s) == "FINAL") return journal::GradeType::FINAL;
    return journal::GradeType::CURRENT;
}

std::string lessonTypeToDb(journal::LessonType t) {
    switch (t) {
        case journal::LessonType::SEMINAR: return "SEMINAR";
        case journal::LessonType::LAB: return "LAB";
        default: return "LECTURE";
    }
}

journal::LessonType dbToLessonType(const char* s) {
    if (s && std::string(s) == "SEMINAR") return journal::LessonType::SEMINAR;
    if (s && std::string(s) == "LAB") return journal::LessonType::LAB;
    return journal::LessonType::LECTURE;
}

std::string attendanceStatusToDb(journal::AttendanceStatus st) {
    switch (st) {
        case journal::AttendanceStatus::PRESENT: return "PRESENT";
        case journal::AttendanceStatus::EXCUSED: return "EXCUSED";
        default: return "ABSENT";
    }
}

journal::AttendanceStatus dbToAttendanceStatus(const char* s) {
    if (s && std::string(s) == "PRESENT") return journal::AttendanceStatus::PRESENT;
    if (s && std::string(s) == "EXCUSED") return journal::AttendanceStatus::EXCUSED;
    return journal::AttendanceStatus::ABSENT;
}

} 

namespace journal {

SqliteRepository::SqliteRepository(const std::string& db_path)
    : db_(db_path) {
}

void SqliteRepository::initialize_schema() {
    db_.execute("PRAGMA foreign_keys = ON;");
    std::string sql =
        "CREATE TABLE IF NOT EXISTS subjects ("
        "id INTEGER PRIMARY KEY, "
        "name TEXT NOT NULL, "
        "semester INTEGER NOT NULL, "
        "control_form TEXT DEFAULT 'EXAM');"

        "CREATE TABLE IF NOT EXISTS persons ("
        "id INTEGER PRIMARY KEY, "
        "name TEXT NOT NULL, "
        "surname TEXT NOT NULL, "
        "role TEXT NOT NULL CHECK(role IN ('student', 'teacher')));"

        "CREATE TABLE IF NOT EXISTS students ("
        "person_id INTEGER PRIMARY KEY REFERENCES persons(id) ON DELETE CASCADE, "
        "group_name TEXT NOT NULL);"

        "CREATE TABLE IF NOT EXISTS grades ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "student_id INTEGER REFERENCES students(person_id) ON DELETE CASCADE, "
        "subject_id INTEGER REFERENCES subjects(id) ON DELETE CASCADE, "
        "value INTEGER NOT NULL CHECK(value BETWEEN 2 AND 5), "
        "date TEXT DEFAULT '', "
        "grade_type TEXT DEFAULT 'CURRENT', "
        "comment TEXT DEFAULT '');"

        "CREATE TABLE IF NOT EXISTS attendance ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "student_id INTEGER REFERENCES students(person_id) ON DELETE CASCADE, "
        "subject_id INTEGER REFERENCES subjects(id) ON DELETE CASCADE, "
        "date TEXT NOT NULL, "
        "lesson_type TEXT NOT NULL, "
        "status TEXT NOT NULL, "
        "UNIQUE(student_id, subject_id, date, lesson_type));"

        "CREATE UNIQUE INDEX IF NOT EXISTS idx_grades_unique_final "
        "ON grades(student_id, subject_id) "
        "WHERE grade_type = 'FINAL';";
    db_.execute(sql);
}

int SqliteRepository::count_subjects() {
    sqlite3_stmt* stmt = nullptr;
    int count = 0;
    if (sqlite3_prepare_v2(db_.handle(), "SELECT COUNT(*) FROM subjects;", -1, &stmt, nullptr) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            count = sqlite3_column_int(stmt, 0);
        }
    }
    sqlite3_finalize(stmt);
    return count;
}

void SqliteRepository::delete_student(int student_id) {
    const char* sql = "DELETE FROM persons WHERE id = ?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(std::string("prepare: ") + sqlite3_errmsg(db_.handle()));
    }
    sqlite3_bind_int(stmt, 1, student_id);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(std::string("delete_student: ") + sqlite3_errmsg(db_.handle()));
    }
}

void SqliteRepository::save_subject(const Subject& s) {
    const char* sql = "INSERT OR REPLACE INTO subjects (id, name, semester, control_form) VALUES (?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(std::string("prepare: ") + sqlite3_errmsg(db_.handle()));
    }
    sqlite3_bind_int(stmt, 1, s.get_id());
    sqlite3_bind_text(stmt, 2, s.get_name().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, s.get_semester());
    std::string form = controlFormToDb(s.get_control_form());
    sqlite3_bind_text(stmt, 4, form.c_str(), -1, SQLITE_TRANSIENT);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(std::string("save_subject: ") + sqlite3_errmsg(db_.handle()));
    }
}

void SqliteRepository::save_student(const Student& s) {
    const char* sql_person = "INSERT OR REPLACE INTO persons (id, name, surname, role) VALUES (?, ?, ?, 'student');";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql_person, -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(std::string("prepare: ") + sqlite3_errmsg(db_.handle()));
    }
    sqlite3_bind_int(stmt, 1, s.get_id());
    sqlite3_bind_text(stmt, 2, s.get_name().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, s.get_surname().c_str(), -1, SQLITE_TRANSIENT);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(std::string("save_student(persons): ") + sqlite3_errmsg(db_.handle()));
    }

    const char* sql_student = "INSERT OR REPLACE INTO students (person_id, group_name) VALUES (?, ?);";
    if (sqlite3_prepare_v2(db_.handle(), sql_student, -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(std::string("prepare: ") + sqlite3_errmsg(db_.handle()));
    }
    sqlite3_bind_int(stmt, 1, s.get_id());
    sqlite3_bind_text(stmt, 2, s.get_group().c_str(), -1, SQLITE_TRANSIENT);
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(std::string("save_student(students): ") + sqlite3_errmsg(db_.handle()));
    }
}

void SqliteRepository::save_grade(int student_id, int subject_id, int value,
                                  const std::string& date, GradeType type, const std::string& comment) {
    const char* sql =
        "INSERT INTO grades (student_id, subject_id, value, date, grade_type, comment) "
        "VALUES (?, ?, ?, ?, ?, ?) "
        "ON CONFLICT(student_id, subject_id) WHERE grade_type = 'FINAL' "
        "DO UPDATE SET value = excluded.value, date = excluded.date, comment = excluded.comment;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(std::string("prepare: ") + sqlite3_errmsg(db_.handle()));
    }
    sqlite3_bind_int(stmt, 1, student_id);
    sqlite3_bind_int(stmt, 2, subject_id);
    sqlite3_bind_int(stmt, 3, value);
    sqlite3_bind_text(stmt, 4, date.c_str(), -1, SQLITE_TRANSIENT);
    std::string t = gradeTypeToDb(type);
    sqlite3_bind_text(stmt, 5, t.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, comment.c_str(), -1, SQLITE_TRANSIENT);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(std::string("save_grade: ") + sqlite3_errmsg(db_.handle()));
    }
}

void SqliteRepository::save_attendance(int student_id, int subject_id, const std::string& date,
                                       LessonType type, AttendanceStatus status) {
    const char* sql = "INSERT OR REPLACE INTO attendance (student_id, subject_id, date, lesson_type, status) VALUES (?, ?, ?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error(std::string("prepare: ") + sqlite3_errmsg(db_.handle()));
    }
    sqlite3_bind_int(stmt, 1, student_id);
    sqlite3_bind_int(stmt, 2, subject_id);
    sqlite3_bind_text(stmt, 3, date.c_str(), -1, SQLITE_TRANSIENT);
    std::string t = lessonTypeToDb(type);
    sqlite3_bind_text(stmt, 4, t.c_str(), -1, SQLITE_TRANSIENT);
    std::string st = attendanceStatusToDb(status);
    sqlite3_bind_text(stmt, 5, st.c_str(), -1, SQLITE_TRANSIENT);
    int rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE) {
        throw std::runtime_error(std::string("save_attendance: ") + sqlite3_errmsg(db_.handle()));
    }
}

std::vector<Subject> SqliteRepository::load_subjects() {
    std::vector<Subject> subjects;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT id, name, semester, control_form FROM subjects;";

    int rc = sqlite3_prepare_v2(db_.handle(), sql, -1, &stmt, nullptr);
    if (rc != SQLITE_OK) {
        std::cerr << "[DB_ERROR] Prepare failed: " << sqlite3_errmsg(db_.handle()) << "\n";
        return subjects;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int id = sqlite3_column_int(stmt, 0);
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        int sem = sqlite3_column_int(stmt, 2);
        const char* form_str = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

        subjects.emplace_back(id, name ? name : "", sem, dbToControlForm(form_str));
    }

    sqlite3_finalize(stmt);
    return subjects;
}

std::vector<Student> SqliteRepository::load_students() {
    std::vector<Student> students;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT p.id, p.name, p.surname, s.group_name "
                      "FROM persons p JOIN students s ON p.id = s.person_id;";

    if (sqlite3_prepare_v2(db_.handle(), sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            const char* surname = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            const char* group = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));

            Student student(id, name ? name : "", surname ? surname : "", group ? group : "");

            sqlite3_stmt* grade_stmt = nullptr;
            const char* grade_sql = "SELECT subject_id, value, date, grade_type, comment FROM grades WHERE student_id = ?;";
            if (sqlite3_prepare_v2(db_.handle(), grade_sql, -1, &grade_stmt, nullptr) == SQLITE_OK) {
                sqlite3_bind_int(grade_stmt, 1, id);
                while (sqlite3_step(grade_stmt) == SQLITE_ROW) {
                    int subject_id = sqlite3_column_int(grade_stmt, 0);
                    int value = sqlite3_column_int(grade_stmt, 1);
                    const char* date = reinterpret_cast<const char*>(sqlite3_column_text(grade_stmt, 2));
                    const char* type_str = reinterpret_cast<const char*>(sqlite3_column_text(grade_stmt, 3));
                    const char* comment = reinterpret_cast<const char*>(sqlite3_column_text(grade_stmt, 4));

                    student.add_grade(subject_id, value,
                                      date ? date : "",
                                      dbToGradeType(type_str),
                                      comment ? comment : "");
                }
            }
            sqlite3_finalize(grade_stmt);

            sqlite3_stmt* att_stmt = nullptr;
            const char* att_sql = "SELECT subject_id, date, lesson_type, status FROM attendance WHERE student_id = ?;";
            if (sqlite3_prepare_v2(db_.handle(), att_sql, -1, &att_stmt, nullptr) == SQLITE_OK) {
                sqlite3_bind_int(att_stmt, 1, id);
                while (sqlite3_step(att_stmt) == SQLITE_ROW) {
                    int subject_id = sqlite3_column_int(att_stmt, 0);
                    const char* date = reinterpret_cast<const char*>(sqlite3_column_text(att_stmt, 1));
                    const char* type_str = reinterpret_cast<const char*>(sqlite3_column_text(att_stmt, 2));
                    const char* status_str = reinterpret_cast<const char*>(sqlite3_column_text(att_stmt, 3));

                    student.mark_attendance(subject_id,
                                            date ? date : "",
                                            dbToLessonType(type_str),
                                            dbToAttendanceStatus(status_str));
                }
            }
            sqlite3_finalize(att_stmt);

            students.push_back(student);
        }
    }
    sqlite3_finalize(stmt);
    return students;
}

} // namespace journal