#include "db_manager.h"
#include "sqlite3.h"
#include <sstream>

namespace journal {

DatabaseConnection::DatabaseConnection(const std::string& db_path) {
    int rc = sqlite3_open(db_path.c_str(), &db_);
    if (rc != SQLITE_OK) {
        std::string err = sqlite3_errmsg(db_);
        sqlite3_close(db_);
        db_ = nullptr;
        throw DatabaseException("Cannot open database: " + err);
    }
    execute("PRAGMA foreign_keys = ON;");
}

DatabaseConnection::~DatabaseConnection() {
    if (db_) {
        sqlite3_close(db_);
    }
}

sqlite3* DatabaseConnection::handle() {
    return db_;
}

void DatabaseConnection::execute(const std::string& sql) {
    char* err_msg = nullptr;
    int rc = sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        std::string err = err_msg ? err_msg : "unknown error";
        sqlite3_free(err_msg);
        throw DatabaseException("SQL error: " + err + " in query: " + sql);
    }
}

}