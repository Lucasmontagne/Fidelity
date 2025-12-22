#include "Flowers.h"
#include "Database.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

QVector<Flower> Flowers::getFlowers() {
    QVector<Flower> flowers;
    QSqlQuery query(Database::qdb());
    query.exec("SELECT id, name, price FROM flowers ORDER BY name");
    
    while (query.next()) {
        Flower flower;
        flower.id = query.value(0).toInt();
        flower.name = query.value(1).toString();
        flower.price = query.value(2).toDouble();
        flowers.append(flower);
    }
    
    return flowers;
}

bool Flowers::addFlower(const QString& name, double price) {
    QSqlQuery query(Database::qdb());
    query.prepare("INSERT INTO flowers (name, price) VALUES (?, ?)");
    query.addBindValue(name);
    query.addBindValue(price);
    
    if (!query.exec()) {
        qDebug() << "Add flower failed:" << query.lastError().text();
        return false;
    }
    
    return true;
}

bool Flowers::updateFlower(int id, const QString& name, double price) {
    QSqlQuery query(Database::qdb());
    query.prepare("UPDATE flowers SET name = ?, price = ? WHERE id = ?");
    query.addBindValue(name);
    query.addBindValue(price);
    query.addBindValue(id);
    
    if (!query.exec()) {
        qDebug() << "Update flower failed:" << query.lastError().text();
        return false;
    }
    
    return true;
}

bool Flowers::deleteFlower(int id) {
    QSqlQuery query(Database::qdb());
    query.prepare("DELETE FROM flowers WHERE id = ?");
    query.addBindValue(id);
    
    if (!query.exec()) {
        qDebug() << "Delete flower failed:" << query.lastError().text();
        return false;
    }
    
    return true;
}