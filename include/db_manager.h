#pragma once
#include <string>
#include <stdexcept>

// Прячем C-заголовки sqlite3 от пользователей нашего класса
struct sqlite3;

namespace journal {

/// \brief RAII-обёртка над sqlite3-подключением (семинар 3)
class DatabaseConnection {
public:
    explicit DatabaseConnection(const std::string& db_path);
    ~DatabaseConnection();

    DatabaseConnection(const DatabaseConnection&) = delete;
    DatabaseConnection& operator=(const DatabaseConnection&) = delete;

    sqlite3* handle();
    void execute(const std::string& sql);

private:
    sqlite3* db_{nullptr};
};

/// \brief Исключение для ошибок БД (семинар 7)
class DatabaseException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

} // namespace journal