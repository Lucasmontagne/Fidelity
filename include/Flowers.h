#ifndef FLOWERS_H
#define FLOWERS_H

#include <QString>
#include <QVector>

struct Flower {
    int id;
    QString name;
    double price;
};

class Flowers {
public:
    static QVector<Flower> getFlowers();
    static bool addFlower(const QString& name, double price);
    static bool updateFlower(int id, const QString& name, double price);
    static bool deleteFlower(int id);
};

#endif // FLOWERS_H