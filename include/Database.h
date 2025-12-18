#pragma once

#include <QSqlDatabase>

class Database {
public:
    static bool connect();
    static QSqlDatabase qdb();
};