#include "journal.h"
#include <iostream>
#include <algorithm>
#include <numeric>

namespace journal {

Journal::Journal(IJournalRepository& repo) : repo_(repo) {}

void Journal::load_data() {
    students_ = repo_.load_students();
    subjects_ = repo_.load_subjects();
}

void Journal::print_all_students() const {
    std::cout << "\n--- Все студенты ---\n";
    for (std::vector<Student>::const_iterator it = students_.begin(); 
         it != students_.end(); ++it) {
        std::cout << *it << std::endl;
    }
}

void Journal::print_all_subjects() const {
    std::cout << "\n--- Все предметы ---\n";
    std::cout << "ID | Название | Семестр | Форма контроля\n";
    std::cout << "----------------------------------------\n";
    
    for (std::vector<Subject>::const_iterator it = subjects_.begin(); 
         it != subjects_.end(); ++it) {
        std::cout << it->get_id() << " | " << it->get_name() 
                  << " | Семестр " << it->get_semester()
                  << " | " << controlFormToString(it->get_control_form()) << "\n";
    }
}

void Journal::print_statement(int subject_id) const {
    const Subject* subject = find_subject(subject_id);
    if (!subject) {
        std::cout << "\nПредмет с ID " << subject_id << " не найден!\n";
        return;
    }

    std::cout << "\n=== ВЕДОМОСТЬ: " << subject->get_name() << " ===\n";
    std::cout << "Студент | Посещаемость | Оценки | Допуск\n";
    std::cout << "--------------------------------------------------\n";

    for (std::vector<Student>::const_iterator it = students_.begin(); 
         it != students_.end(); ++it) {
        int attendance = it->get_attendance_percentage(subject_id);
        bool admitted = it->is_admitted(subject_id);
        
        std::cout << it->get_surname() << " " << it->get_name() 
                  << " | " << attendance << "%"
                  << " | ";
        
        const std::map<int, std::vector<Grade>>& grades = it->get_grades();
        std::map<int, std::vector<Grade>>::const_iterator grade_it = grades.find(subject_id);
        
        if (grade_it != grades.end()) {
            for (std::vector<Grade>::const_iterator g_it = grade_it->second.begin(); 
                 g_it != grade_it->second.end(); ++g_it) {
                std::cout << g_it->getValue() << " ";
            }
        } else {
            std::cout << "нет оценок";
        }
        
        std::cout << " | " << (admitted ? "Допущен" : "Не допущен") << "\n";
    }
}

void Journal::print_student_record(int student_id) const {
    const Student* student = find_student(student_id);
    if (!student) {
        std::cout << "\nСтудент с ID " << student_id << " не найден!\n";
        return;
    }

    std::cout << "\n=== ЗАЧЁТНАЯ КНИЖКА: " << student->get_surname() << " " 
              << student->get_name() << " (группа " << student->get_group() << ") ===\n";
    std::cout << "Предмет | Форма контроля | Посещаемость | Допуск | Итог\n";
    std::cout << "---------------------------------------------------------------\n";

    const std::map<int, std::vector<Grade>>& grades = student->get_grades();

    for (std::vector<Subject>::const_iterator subj_it = subjects_.begin(); 
         subj_it != subjects_.end(); ++subj_it) {
        
        int subject_id = subj_it->get_id();
        std::string subject_name = subj_it->get_name();
        ControlForm form = subj_it->get_control_form();
        
        int attendance = student->get_attendance_percentage(subject_id);
        bool admitted = student->is_admitted(subject_id);
        
        int final_grade = 0;
        std::map<int, std::vector<Grade>>::const_iterator grade_it = grades.find(subject_id);
        if (grade_it != grades.end()) {
            for (std::vector<Grade>::const_iterator g_it = grade_it->second.begin(); 
                 g_it != grade_it->second.end(); ++g_it) {
                if (g_it->getType() == GradeType::FINAL) {
                    final_grade = g_it->getValue();
                    break;
                }
            }
        }
        
        std::cout << subject_name << " | " << controlFormToString(form)
                  << " | " << attendance << "%"
                  << " | " << (admitted ? "Допущен" : "Не допущен") << " | ";
        
        if (form == ControlForm::PASS) {
            std::cout << (final_grade >= 3 ? "Зачтено" : "Не зачтено");
        } else {
            std::cout << (final_grade > 0 ? std::to_string(final_grade) : "Не сдан");
        }
        std::cout << "\n";
    }
}

void Journal::print_group_summary() const {
    std::cout << "\n=== СВОДНЫЙ ОТЧЁТ ПО ГРУППЕ ===\n";
    
    int total_students = static_cast<int>(students_.size());
    int failing_students = 0;
    int with_finals = 0;
    double total_average = 0.0;
    
    for (std::vector<Student>::const_iterator it = students_.begin(); 
         it != students_.end(); ++it) {
        double avg = it->get_average_grade();
        if (avg > 0.0) {
            total_average += avg;
            with_finals++;
        }
        
        bool debtor = false;
        const std::map<int, std::vector<Grade>>& grades = it->get_grades();
        for (std::map<int, std::vector<Grade>>::const_iterator g = grades.begin(); 
             g != grades.end(); ++g) {
            for (std::vector<Grade>::const_iterator v = g->second.begin(); 
                 v != g->second.end(); ++v) {
                if (v->getType() == GradeType::FINAL && v->getValue() < 3) {
                    debtor = true;
                }
            }
        }
        
        if (debtor) {
            failing_students++;
            std::cout << "Должник: " << it->get_surname() << " " << it->get_name() 
                      << " | Средний балл: " << avg << "\n";
        }
    }
    
    std::cout << "\nВсего студентов: " << total_students << "\n";
    std::cout << "Должников: " << failing_students << "\n";
    if (with_finals > 0) {
        std::cout << "Средний балл группы (по итогам): " << (total_average / with_finals) << "\n";
    }
}

const Student* Journal::find_student(int student_id) const {
    for (std::vector<Student>::const_iterator it = students_.begin(); 
         it != students_.end(); ++it) {
        if (it->get_id() == student_id) {
            return &(*it);
        }
    }
    return nullptr;
}

const Subject* Journal::find_subject(int subject_id) const {
    for (std::vector<Subject>::const_iterator it = subjects_.begin(); 
         it != subjects_.end(); ++it) {
        if (it->get_id() == subject_id) {
            return &(*it);
        }
    }
    return nullptr;
}

} 