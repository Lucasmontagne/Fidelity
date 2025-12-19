#include "Database.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QDebug>

bool Database::connect() {
    QSqlDatabase qdb = QSqlDatabase::addDatabase("QSQLITE");
    qdb.setDatabaseName("fidelity.db");
    if (!qdb.open()) {
        qDebug() << "Database open failed:" << qdb.lastError().text();
        return false;
    }

    QSqlQuery query(qdb);
    if (!query.exec("CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, email TEXT)")) {
        qDebug() << "Create users table failed:" << query.lastError().text();
        return false;
    }
    if (!query.exec("CREATE TABLE IF NOT EXISTS products (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT, price REAL)")) {
        qDebug() << "Create products table failed:" << query.lastError().text();
        return false;
    }
    if (!query.exec("CREATE TABLE IF NOT EXISTS purchases (id INTEGER PRIMARY KEY AUTOINCREMENT, user_id INTEGER, product_id INTEGER, date TEXT)")) {
        qDebug() << "Create purchases table failed:" << query.lastError().text();
        return false;
    }

    return true;
}

QSqlDatabase Database::qdb() {
    return QSqlDatabase::database();
}