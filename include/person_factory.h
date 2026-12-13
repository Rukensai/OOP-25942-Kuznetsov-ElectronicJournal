#pragma once
#include "person.h"
#include "student.h"
#include "teacher.h"
#include <memory>
#include <string>

namespace journal {

/// \brief Фабрика
class PersonFactory {
public:
    /// \brief Студента или преподавателя
    static std::unique_ptr<Person> create_person(const std::string& type, int id, const std::string& name, const std::string& surname, const std::string& extra_info);
};

} 