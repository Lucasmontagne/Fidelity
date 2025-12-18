#include "Database.h"
#include <iostream>
#include <QSqlDatabase>
#include <QSqlError>

static sqlite3* db_instance = nullptr;

bool Database::connect() {
    if (sqlite3_open("fidelity.db", &db_instance) != SQLITE_OK) {
        std::cerr << "Cannot open database" << std::endl;
        return false;
    }

    const char* sql = "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, email TEXT);"
                      "CREATE TABLE IF NOT EXISTS products (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, price REAL);"
                      "CREATE TABLE IF NOT EXISTS purchases (id INTEGER PRIMARY KEY AUTOINCREMENT, user_id INTEGER, product_id INTEGER, date TEXT);";

    char* errMsg = nullptr;
    if (sqlite3_exec(db_instance, sql, nullptr, nullptr, &errMsg) != SQLITE_OK) {
        std::cerr << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    // Set up QSqlDatabase
    QSqlDatabase qdb = QSqlDatabase::addDatabase("QSQLITE");
    qdb.setDatabaseName("fidelity.db");
    if (!qdb.open()) {
        std::cerr << "Cannot open QSqlDatabase: " << qdb.lastError().text().toStdString() << std::endl;
        return false;
    }

    return true;
}

sqlite3* Database::db() {
    return db_instance;
}

QSqlDatabase Database::qdb() {
    return QSqlDatabase::database();
}