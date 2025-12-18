#include "ProductRegistration.h"
#include "Database.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QMessageBox>

ProductRegistration::ProductRegistration(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(new QLabel("Product Name:"));
    nameEdit = new QLineEdit;
    layout->addWidget(nameEdit);
    layout->addWidget(new QLabel("Price:"));
    priceEdit = new QLineEdit;
    layout->addWidget(priceEdit);
    registerButton = new QPushButton("Register");
    connect(registerButton, &QPushButton::clicked, this, &ProductRegistration::registerProduct);
    layout->addWidget(registerButton);
    setLayout(layout);
}

void ProductRegistration::registerProduct() {
    QString name = nameEdit->text();
    QString priceStr = priceEdit->text();
    bool ok;
    double price = priceStr.toDouble(&ok);
    if (name.isEmpty() || !ok) {
        QMessageBox::warning(this, "Error", "Please enter valid name and price");
        return;
    }

    QSqlQuery query(Database::qdb());
    query.prepare("INSERT INTO products (name, price) VALUES (?, ?)");
    query.addBindValue(name);
    query.addBindValue(price);
    if (query.exec()) {
        QMessageBox::information(this, "Success", "Product registered");
        nameEdit->clear();
        priceEdit->clear();
    } else {
        QMessageBox::warning(this, "Error", "Failed to register product");
    }
}