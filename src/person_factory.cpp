#include "person_factory.h"
#include <stdexcept>

namespace journal {

std::unique_ptr<Person> PersonFactory::create_person(const std::string& type, int id, const std::string& name, const std::string& surname, const std::string& extra_info) {                                                                                                                                                             
    if (type == "student") {
        return std::make_unique<Student>(id, name, surname, extra_info);
    } else if (type == "teacher") {
        return std::make_unique<Teacher>(id, name, surname, extra_info); 
    } else {
        throw std::invalid_argument("Unknown person type: " + type);
    }
}

} 