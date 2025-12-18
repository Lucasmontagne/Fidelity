#include "AddPurchase.h"
#include "Database.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QMessageBox>
#include <QDateTime>

AddPurchase::AddPurchase(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(new QLabel("Select User:"));
    userCombo = new QComboBox;
    layout->addWidget(userCombo);
    layout->addWidget(new QLabel("Select Product:"));
    productCombo = new QComboBox;
    layout->addWidget(productCombo);
    addButton = new QPushButton("Add Purchase");
    connect(addButton, &QPushButton::clicked, this, &AddPurchase::addPurchase);
    layout->addWidget(addButton);
    setLayout(layout);
    loadUsers();
    loadProducts();
}

void AddPurchase::loadUsers() {
    userCombo->clear();
    QSqlQuery query(Database::qdb());
    query.exec("SELECT id, name FROM users");
    while (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        userCombo->addItem(name, id);
    }
}

void AddPurchase::loadProducts() {
    productCombo->clear();
    QSqlQuery query(Database::qdb());
    query.exec("SELECT id, name FROM products");
    while (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        productCombo->addItem(name, id);
    }
}

void AddPurchase::addPurchase() {
    if (userCombo->currentIndex() == -1 || productCombo->currentIndex() == -1) {
        QMessageBox::warning(this, "Error", "Please select user and product");
        return;
    }

    int userId = userCombo->currentData().toInt();
    int productId = productCombo->currentData().toInt();
    QString date = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    QSqlQuery query(Database::qdb());
    query.prepare("INSERT INTO purchases (user_id, product_id, date) VALUES (?, ?, ?)");
    query.addBindValue(userId);
    query.addBindValue(productId);
    query.addBindValue(date);
    if (query.exec()) {
        QMessageBox::information(this, "Success", "Purchase added");
    } else {
        QMessageBox::warning(this, "Error", "Failed to add purchase");
    }
}