#include "subject.h"

namespace journal {

Subject::Subject(int id, const std::string& name, int semester, ControlForm control_form)
    : id_(id), name_(name), semester_(semester), control_form_(control_form) {
}

}