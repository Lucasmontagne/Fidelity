#include "Database.h"
#include <iostream>
#include <string>
#include <vector>
#include <ctime>

struct User {
    int id;
    std::string name;
    std::string email;
};

struct Product {
    int id;
    std::string name;
    double price;
};

std::vector<User> getUsers() {
    std::vector<User> users;
    sqlite3* db = Database::db();
    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, name, email FROM users";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            User u;
            u.id = sqlite3_column_int(stmt, 0);
            u.name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            u.email = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            users.push_back(u);
        }
        sqlite3_finalize(stmt);
    }
    return users;
}

std::vector<Product> getProducts() {
    std::vector<Product> products;
    sqlite3* db = Database::db();
    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, name, price FROM products";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Product p;
            p.id = sqlite3_column_int(stmt, 0);
            p.name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            p.price = sqlite3_column_double(stmt, 2);
            products.push_back(p);
        }
        sqlite3_finalize(stmt);
    }
    return products;
}

void registerUser() {
    std::string name, email;
    std::cout << "Enter name: ";
    std::getline(std::cin, name);
    std::cout << "Enter email: ";
    std::getline(std::cin, email);

    if (name.empty() || email.empty()) {
        std::cout << "Error: Fill all fields" << std::endl;
        return;
    }

    sqlite3* db = Database::db();
    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO users (name, email) VALUES (?, ?)";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cout << "Error preparing statement" << std::endl;
        return;
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, email.c_str(), -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::cout << "Error inserting user" << std::endl;
    } else {
        std::cout << "User registered successfully" << std::endl;
    }
    sqlite3_finalize(stmt);
}

void registerProduct() {
    std::string name, price_str;
    std::cout << "Enter product name: ";
    std::getline(std::cin, name);
    std::cout << "Enter price: ";
    std::getline(std::cin, price_str);

    if (name.empty() || price_str.empty()) {
        std::cout << "Error: Fill all fields" << std::endl;
        return;
    }

    double price = std::stod(price_str);

    sqlite3* db = Database::db();
    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO products (name, price) VALUES (?, ?)";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cout << "Error preparing statement" << std::endl;
        return;
    }

    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 2, price);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::cout << "Error inserting product" << std::endl;
    } else {
        std::cout << "Product registered successfully" << std::endl;
    }
    sqlite3_finalize(stmt);
}

void addPurchase() {
    auto users = getUsers();
    if (users.empty()) {
        std::cout << "No users available" << std::endl;
        return;
    }

    std::cout << "Select user:" << std::endl;
    for (size_t i = 0; i < users.size(); ++i) {
        std::cout << i + 1 << ". " << users[i].name << " (" << users[i].email << ")" << std::endl;
    }

    int user_choice;
    std::cin >> user_choice;
    std::cin.ignore(); // ignore newline
    if (user_choice < 1 || user_choice > static_cast<int>(users.size())) {
        std::cout << "Invalid choice" << std::endl;
        return;
    }

    auto products = getProducts();
    if (products.empty()) {
        std::cout << "No products available" << std::endl;
        return;
    }

    std::cout << "Select product:" << std::endl;
    for (size_t i = 0; i < products.size(); ++i) {
        std::cout << i + 1 << ". " << products[i].name << " ($" << products[i].price << ")" << std::endl;
    }

    int product_choice;
    std::cin >> product_choice;
    std::cin.ignore();
    if (product_choice < 1 || product_choice > static_cast<int>(products.size())) {
        std::cout << "Invalid choice" << std::endl;
        return;
    }

    int user_id = users[user_choice - 1].id;
    int product_id = products[product_choice - 1].id;

    time_t now = time(0);
    tm* ltm = localtime(&now);
    char date[20];
    strftime(date, sizeof(date), "%Y-%m-%d %H:%M:%S", ltm);

    sqlite3* db = Database::db();
    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO purchases (user_id, product_id, date) VALUES (?, ?, ?)";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cout << "Error preparing statement" << std::endl;
        return;
    }

    sqlite3_bind_int(stmt, 1, user_id);
    sqlite3_bind_int(stmt, 2, product_id);
    sqlite3_bind_text(stmt, 3, date, -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::cout << "Error adding purchase" << std::endl;
    } else {
        std::cout << "Purchase added successfully" << std::endl;
    }
    sqlite3_finalize(stmt);
}

int main() {
    if (!Database::connect()) {
        return 1;
    }

    while (true) {
        std::cout << "\nFidelity App Menu:" << std::endl;
        std::cout << "1. Register User" << std::endl;
        std::cout << "2. Register Product" << std::endl;
        std::cout << "3. Add Purchase" << std::endl;
        std::cout << "4. Exit" << std::endl;
        std::cout << "Choose an option: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(); // ignore newline

        switch (choice) {
        case 1:
            registerUser();
            break;
        case 2:
            registerProduct();
            break;
        case 3:
            addPurchase();
            break;
        case 4:
            return 0;
        default:
            std::cout << "Invalid option" << std::endl;
        }
    }

    return 0;
}