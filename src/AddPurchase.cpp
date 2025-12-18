#include "AddPurchase.h"
#include "Database.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QMessageBox>
#include <QDateTime>

AddPurchase::AddPurchase(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout;
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(15);

    QLabel *titleLabel = new QLabel("Associer un achat à un client");
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #333;");
    layout->addWidget(titleLabel);

    layout->addSpacing(10);

    QLabel *userLabel = new QLabel("Sélectionner le client :");
    userLabel->setStyleSheet("font-weight: bold;");
    layout->addWidget(userLabel);

    userCombo = new QComboBox;
    userCombo->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    layout->addWidget(userCombo);

    QLabel *productLabel = new QLabel("Sélectionner l'article :");
    productLabel->setStyleSheet("font-weight: bold;");
    layout->addWidget(productLabel);

    productCombo = new QComboBox;
    productCombo->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    layout->addWidget(productCombo);

    layout->addSpacing(20);

    addButton = new QPushButton("Associer l'achat");
    addButton->setStyleSheet(
        "QPushButton { background-color: #FF9800; color: white; padding: 10px 20px; border: none; border-radius: 5px; font-size: 14px; }"
        "QPushButton:hover { background-color: #F57C00; }"
        "QPushButton:pressed { background-color: #EF6C00; }"
    );
    connect(addButton, &QPushButton::clicked, this, &AddPurchase::addPurchase);
    layout->addWidget(addButton);

    layout->addStretch();

    setLayout(layout);
    loadUsers();
    loadProducts();
}

void AddPurchase::loadUsers() {
    userCombo->clear();
    QSqlQuery query(Database::qdb());
    query.exec("SELECT id, name, email FROM users");
    while (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        QString email = query.value(2).toString();
        userCombo->addItem(name + " (" + email + ")", id);
    }
}

void AddPurchase::loadProducts() {
    productCombo->clear();
    QSqlQuery query(Database::qdb());
    query.exec("SELECT id, name, price FROM products");
    while (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        double price = query.value(2).toDouble();
        productCombo->addItem(name + " (" + QString::number(price) + "€)", id);
    }
}

void AddPurchase::addPurchase() {
    if (userCombo->currentIndex() == -1 || productCombo->currentIndex() == -1) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un client et un article");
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
        QMessageBox::information(this, "Succès", "Achat associé avec succès");
        emit purchaseAdded(userId);
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de l'association de l'achat");
    }
}

void AddPurchase::resetCombos() {
    userCombo->setCurrentIndex(-1);
    productCombo->setCurrentIndex(-1);
}