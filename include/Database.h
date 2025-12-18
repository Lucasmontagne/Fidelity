#pragma once

#include <sqlite3.h>
#include <QSqlDatabase>

class Database {
public:
    static bool connect();
    static sqlite3* db();
    static QSqlDatabase qdb();
};