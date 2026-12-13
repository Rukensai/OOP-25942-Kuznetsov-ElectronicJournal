#pragma once
#include <string>
#include <iostream>

namespace journal {

class Person {
protected:
    int id_;
    std::string name_;
    std::string surname_;

public:
    Person(int id, const std::string& name, const std::string& surname);
    virtual ~Person();

    virtual std::string get_info() const = 0;

    int get_id() const;
    std::string get_name() const;
    std::string get_surname() const;
};

} 