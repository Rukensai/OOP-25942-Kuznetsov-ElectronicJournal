#pragma once
#include <string>

namespace journal {

enum class ControlForm {
    EXAM,       
    PASS,       
    DIFF_PASS  
};

inline std::string controlFormToString(ControlForm form) {
    switch (form) {
        case ControlForm::EXAM:      return "Экзамен";
        case ControlForm::PASS:      return "Зачёт";
        case ControlForm::DIFF_PASS: return "Диф. зачёт";
    }
    return "Неизвестно";
}

class Subject {
private:
    int id_;
    std::string name_;
    int semester_;
    ControlForm control_form_;

public:
    Subject(int id, const std::string& name, int semester, ControlForm control_form = ControlForm::EXAM);

    int get_id() const { return id_; }
    const std::string& get_name() const { return name_; }
    int get_semester() const { return semester_; }
    ControlForm get_control_form() const { return control_form_; }
};

}