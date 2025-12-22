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
    if (!query.exec("CREATE TABLE IF NOT EXISTS products (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT UNIQUE, price REAL)")) {
        qDebug() << "Create products table failed:" << query.lastError().text();
        return false;
    }
    if (!query.exec("CREATE TABLE IF NOT EXISTS purchases (id INTEGER PRIMARY KEY AUTOINCREMENT, user_id INTEGER, product_id INTEGER, date TEXT)")) {
        qDebug() << "Create purchases table failed:" << query.lastError().text();
        return false;
    }
    if (!query.exec("CREATE TABLE IF NOT EXISTS bouquet_compositions (id INTEGER PRIMARY KEY AUTOINCREMENT, purchase_id INTEGER, flower_type TEXT, quantity INTEGER, unit_price REAL)")) {
        qDebug() << "Create bouquet_compositions table failed:" << query.lastError().text();
        return false;
    }
    
    // Insert default Handmade Bouquet product if it doesn't exist
    if (!query.exec("INSERT INTO products (name, price) SELECT 'Handmade Bouquet', 0.0 WHERE NOT EXISTS (SELECT 1 FROM products WHERE name = 'Handmade Bouquet');")) {
        qDebug() << "Insert bouquet product failed:" << query.lastError().text();
        return false;
    }

    return true;
}

QSqlDatabase Database::qdb() {
    return QSqlDatabase::database();
}