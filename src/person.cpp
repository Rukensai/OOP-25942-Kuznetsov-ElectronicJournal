#include "person.h"

namespace journal {

Person::Person(int id, const std::string& name, const std::string& surname)
    : id_(id), name_(name), surname_(surname) {
}

Person::~Person() {
}

int Person::get_id() const { return id_; }
std::string Person::get_name() const { return name_; }
std::string Person::get_surname() const { return surname_; }

} 