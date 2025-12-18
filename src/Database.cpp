#include "Database.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

bool Database::connect() {
    QSqlDatabase qdb = QSqlDatabase::addDatabase("QSQLITE");
    qdb.setDatabaseName("fidelity.db");
    if (!qdb.open()) {
        return false;
    }

    QSqlQuery query(qdb);
    query.exec("CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, email TEXT)");
    query.exec("CREATE TABLE IF NOT EXISTS products (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, price REAL)");
    query.exec("CREATE TABLE IF NOT EXISTS purchases (id INTEGER PRIMARY KEY AUTOINCREMENT, user_id INTEGER, product_id INTEGER, date TEXT)");

    return true;
}

QSqlDatabase Database::qdb() {
    return QSqlDatabase::database();
}