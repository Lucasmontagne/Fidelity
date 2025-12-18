#pragma once

#include <sqlite3.h>

class Database {
public:
    static bool connect();
    static sqlite3* db();
};