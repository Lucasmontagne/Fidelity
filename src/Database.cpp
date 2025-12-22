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
    if (!query.exec("CREATE TABLE IF NOT EXISTS flowers (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT UNIQUE, price REAL)")) {
        qDebug() << "Create flowers table failed:" << query.lastError().text();
        return false;
    }
    
    // Insert default Bouquet product if it doesn't exist
    if (!query.exec("INSERT INTO products (name, price) SELECT 'Bouquet', 0.0 WHERE NOT EXISTS (SELECT 1 FROM products WHERE name = 'Bouquet');")) {
        qDebug() << "Insert bouquet product failed:" << query.lastError().text();
        return false;
    }

    // Insert default flowers if they don't exist
    QVector<QPair<QString, double>> defaultFlowers = {
        {"Alstroemères", 2.5},
        {"Chrisanthèmes", 2},
        {"Freesias", 2.9},
        {"Gerberas", 3.5},
        {"Gypsophile", 2.5},
        {"Lys", 4.9},
        {"Marguerites", 1.0},
        {"Orchidées", 4.0},
        {"Pivoines", 4.9},
        {"Roses", 3.5},
        {"Tulipes", 2.9},
        {"Œillets", 2.5},
    };
    
    for (const auto& flower : defaultFlowers) {
        query.prepare("INSERT OR IGNORE INTO flowers (name, price) VALUES (?, ?)");
        query.addBindValue(flower.first);
        query.addBindValue(flower.second);
        if (!query.exec()) {
            qDebug() << "Insert default flower failed:" << query.lastError().text();
        }
    }

    return true;
}

QSqlDatabase Database::qdb() {
    return QSqlDatabase::database();
}