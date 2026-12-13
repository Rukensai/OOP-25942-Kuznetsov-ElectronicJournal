#include "sqlite_repository.h"
#include "journal.h"
#include <iostream>
#include <limits>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

void clear_input_buffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool read_int(const std::string& prompt, int& out_value) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> out_value) {
            clear_input_buffer();
            return true;
        }
        if (std::cin.eof()) {
            return false;
        }
        clear_input_buffer();
        std::cout << "Ошибка ввода: введите целое число.\n";
    }
}

void initialize_subjects(journal::SqliteRepository& repo) {
    repo.save_subject(journal::Subject(1, "Иностранный язык", 3, journal::ControlForm::PASS));
    repo.save_subject(journal::Subject(2, "Введение в проект", 3, journal::ControlForm::PASS));
    repo.save_subject(journal::Subject(3, "Методы алгоритмов и анализ", 3, journal::ControlForm::EXAM));
    repo.save_subject(journal::Subject(4, "Физкультура и спорт", 3, journal::ControlForm::PASS));
    repo.save_subject(journal::Subject(5, "Основы ООП", 3, journal::ControlForm::DIFF_PASS));
    repo.save_subject(journal::Subject(6, "Компьютерная инженерная графика", 3, journal::ControlForm::EXAM));
    repo.save_subject(journal::Subject(7, "Операционные системы", 3, journal::ControlForm::DIFF_PASS));
    repo.save_subject(journal::Subject(8, "Теория вероятностей и математическая статистика", 3, journal::ControlForm::EXAM));
    repo.save_subject(journal::Subject(9, "Теория БД SQL", 3, journal::ControlForm::DIFF_PASS));
}

void add_subject(journal::SqliteRepository& repo) {
    int id, semester, form_choice;
    std::string name;

    if (!read_int("Введите ID предмета: ", id)) return;

    std::cout << "Введите название предмета: ";
    std::getline(std::cin, name);

    if (!read_int("Введите номер семестра: ", semester)) return;
    if (!read_int("Форма контроля (1 - Экзамен, 2 - Зачёт, 3 - Диф. зачёт): ", form_choice)) return;

    journal::ControlForm form = journal::ControlForm::EXAM;
    if (form_choice == 2) form = journal::ControlForm::PASS;
    else if (form_choice == 3) form = journal::ControlForm::DIFF_PASS;

    journal::Subject subject(id, name, semester, form);
    repo.save_subject(subject);
    std::cout << "Предмет добавлен!\n";
}

void add_student(journal::SqliteRepository& repo) {
    int id;
    std::string name, surname, group;

    if (!read_int("Введите ID студента: ", id)) return;

    std::cout << "Введите имя: ";
    std::getline(std::cin, name);

    std::cout << "Введите фамилию: ";
    std::getline(std::cin, surname);

    std::cout << "Введите группу: ";
    std::getline(std::cin, group);

    journal::Student student(id, name, surname, group);
    repo.save_student(student);
    std::cout << "Студент добавлен!\n";
}

void add_grade(journal::SqliteRepository& repo) {
    int student_id, subject_id, value, type_choice;
    std::string date, comment;

    if (!read_int("Введите ID студента: ", student_id)) return;
    if (!read_int("Введите ID предмета: ", subject_id)) return;
    if (!read_int("Введите оценку (2-5): ", value)) return;

    if (value < 2 || value > 5) {
        std::cerr << "Ошибка: оценка должна быть от 2 до 5. Операция отменена.\n";
        return;
    }

    if (!read_int("Тип оценки (1 - Текущая, 2 - КР, 3 - Итог): ", type_choice)) return;

    std::cout << "Введите дату (YYYY-MM-DD): ";
    std::getline(std::cin, date);

    std::cout << "Введите комментарий (или нажмите Enter): ";
    std::getline(std::cin, comment);

    journal::GradeType type = journal::GradeType::CURRENT;
    if (type_choice == 2) type = journal::GradeType::KR;
    else if (type_choice == 3) type = journal::GradeType::FINAL;

    try {
        repo.save_grade(student_id, subject_id, value, date, type, comment);
        std::cout << "Оценка добавлена!\n";
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
    }
}

void mark_attendance(journal::SqliteRepository& repo) {
    int student_id, subject_id, type_choice, status_choice;
    std::string date;

    if (!read_int("Введите ID студента: ", student_id)) return;
    if (!read_int("Введите ID предмета: ", subject_id)) return;

    std::cout << "Введите дату (YYYY-MM-DD): ";
    std::getline(std::cin, date);

    if (!read_int("Тип занятия (1 - Лекция, 2 - Семинар, 3 - Лабораторная): ", type_choice)) return;
    if (!read_int("Статус (1 - Был, 2 - Не был, 3 - Уваж. причина): ", status_choice)) return;

    journal::LessonType type = journal::LessonType::LECTURE;
    if (type_choice == 2) type = journal::LessonType::SEMINAR;
    else if (type_choice == 3) type = journal::LessonType::LAB;

    journal::AttendanceStatus status = journal::AttendanceStatus::ABSENT;
    if (status_choice == 1) status = journal::AttendanceStatus::PRESENT;
    else if (status_choice == 3) status = journal::AttendanceStatus::EXCUSED;

    repo.save_attendance(student_id, subject_id, date, type, status);
    std::cout << "Посещаемость отмечена!\n";
}

void show_menu() {
    std::cout << "\n=== Электронный журнал ===\n";
    std::cout << "1. Добавить предмет\n";
    std::cout << "2. Добавить студента\n";
    std::cout << "3. Выставить оценку\n";
    std::cout << "4. Отметить посещаемость\n";
    std::cout << "5. Показать всех студентов\n";
    std::cout << "6. Показать все предметы\n";
    std::cout << "7. Ведомость по предмету\n";
    std::cout << "8. Зачётная книжка студента\n";
    std::cout << "9. Удалить студента\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите пункт: ";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try {
        journal::SqliteRepository repo("journal.db");
        repo.initialize_schema();
        if (repo.count_subjects() == 0) {
            initialize_subjects(repo);
        }

        journal::Journal journal(repo);
        journal.load_data();

        int choice = -1;
        do {
            show_menu();
            if (!(std::cin >> choice)) {
                if (std::cin.eof()) {
                    std::cout << "\nОбнаружен конец ввода. Завершение программы.\n";
                    break;
                }
                clear_input_buffer();
                std::cout << "Ошибка ввода: введите цифру пункта меню.\n";
                choice = -1;
                continue;
            }
            clear_input_buffer();

            try {
                switch (choice) {
                    case 1:
                        add_subject(repo);
                        journal.load_data();
                        break;
                    case 2:
                        add_student(repo);
                        journal.load_data();
                        break;
                    case 3:
                        add_grade(repo);
                        journal.load_data();
                        break;
                    case 4:
                        mark_attendance(repo);
                        journal.load_data();
                        break;
                    case 5:
                        journal.print_all_students();
                        break;
                    case 6:
                        journal.print_all_subjects();
                        break;
                    case 7: {
                        int subject_id;
                        if (read_int("Введите ID предмета: ", subject_id)) {
                            journal.print_statement(subject_id);
                        }
                        break;
                    }
                    case 8: {
                        int student_id;
                        if (read_int("Введите ID студента: ", student_id)) {
                            journal.print_student_record(student_id);
                        }
                        break;
                    }
                    case 9: {
                        int student_id;
                        if (read_int("Введите ID студента для удаления: ", student_id)) {
                            repo.delete_student(student_id);
                            journal.load_data();
                            std::cout << "Студент удалён.\n";
                        }
                        break;
                    }
                    case 0:
                        std::cout << "Выход из программы.\n";
                        break;
                    default:
                        std::cout << "Неверный пункт меню. Попробуйте снова.\n";
                }
            } catch (const std::exception& e) {
                std::cerr << "Ошибка: " << e.what() << "\n";
            }
        } while (choice != 0);

    } catch (const std::exception& e) {
        std::cerr << "Fatal Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}