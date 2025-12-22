#include "AddPurchase.h"
#include "Database.h"
#include "Flowers.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QMessageBox>
#include <QDateTime>
#include <QGroupBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QSpinBox>
#include <QOverload>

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
    layout->addWidget(addButton);

    layout->addStretch();

    setLayout(layout);
    loadUsers();
    loadProducts();

    // Bouquet composition UI
    bouquetGroup = new QGroupBox("Composer le bouquet");
    bouquetGrid = new QGridLayout;
    
    QVector<Flower> flowers = Flowers::getFlowers();
    int row = 0;
    int col = 0;
    const int maxCols = 2;
    
    for (const Flower& flower : flowers) {
        QLabel* nameLabel = new QLabel(flower.name + " (" + QString::number(flower.price) + "€)");
        QSpinBox* spinBox = new QSpinBox;
        spinBox->setRange(0, 100);
        
        bouquetGrid->addWidget(nameLabel, row, col * 2);
        bouquetGrid->addWidget(spinBox, row, col * 2 + 1);
        
        flowerSpins.append(spinBox);
        
        connect(spinBox, qOverload<int>(&QSpinBox::valueChanged), this, &AddPurchase::updateBouquetPrice);
        
        col++;
        if (col >= maxCols) {
            col = 0;
            row++;
        }
    }
    
    bouquetGroup->setLayout(bouquetGrid);
    layout->addWidget(bouquetGroup);
    bouquetGroup->setVisible(false);

    connect(addButton, &QPushButton::clicked, this, &AddPurchase::addPurchase);
    connect(productCombo, qOverload<const QString &>(&QComboBox::currentTextChanged), this, &AddPurchase::onProductChanged);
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

void AddPurchase::loadFlowers() {
    // Clear existing flower widgets
    for (QSpinBox* spin : flowerSpins) {
        bouquetGrid->removeWidget(spin);
        delete spin;
    }
    flowerSpins.clear();
    
    // Clear all labels from the grid
    QLayoutItem* item;
    while ((item = bouquetGrid->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    
    // Recreate flower widgets
    QVector<Flower> flowers = Flowers::getFlowers();
    int row = 0;
    int col = 0;
    const int maxCols = 2;
    
    for (const Flower& flower : flowers) {
        QLabel* nameLabel = new QLabel(flower.name + " (" + QString::number(flower.price) + "€)");
        QSpinBox* spinBox = new QSpinBox;
        spinBox->setRange(0, 100);
        
        bouquetGrid->addWidget(nameLabel, row, col * 2);
        bouquetGrid->addWidget(spinBox, row, col * 2 + 1);
        
        flowerSpins.append(spinBox);
        
        connect(spinBox, qOverload<int>(&QSpinBox::valueChanged), this, &AddPurchase::updateBouquetPrice);
        
        col++;
        if (col >= maxCols) {
            col = 0;
            row++;
        }
    }
    
    updateBouquetPrice();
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
    
    // Check if this is a bouquet purchase
    QString productName = productCombo->currentText();
    bool isBouquet = productName.startsWith("Handmade Bouquet");
    
    if (isBouquet) {
        // Calculate total price
        QVector<Flower> flowers = Flowers::getFlowers();
        double total = 0.0;
        for (int i = 0; i < flowers.size() && i < flowerSpins.size(); ++i) {
            total += flowerSpins[i]->value() * flowers[i].price;
        }
        
        // Update the bouquet product price in database
        query.prepare("UPDATE products SET price = ? WHERE id = ?");
        query.addBindValue(total);
        query.addBindValue(productId);
        if (!query.exec()) {
            QMessageBox::warning(this, "Erreur", "Échec de la mise à jour du prix du bouquet");
            return;
        }
    }

    query.prepare("INSERT INTO purchases (user_id, product_id, date) VALUES (?, ?, ?)");
    query.addBindValue(userId);
    query.addBindValue(productId);
    query.addBindValue(date);
    if (query.exec()) {
        int purchaseId = query.lastInsertId().toInt();
        
        if (isBouquet) {
            // Insert bouquet compositions
            QVector<Flower> flowers = Flowers::getFlowers();
            for (int i = 0; i < flowers.size() && i < flowerSpins.size(); ++i) {
                if (flowerSpins[i]->value() > 0) {
                    query.prepare("INSERT INTO bouquet_compositions (purchase_id, flower_type, quantity, unit_price) VALUES (?, ?, ?, ?)");
                    query.addBindValue(purchaseId);
                    query.addBindValue(flowers[i].name);
                    query.addBindValue(flowerSpins[i]->value());
                    query.addBindValue(flowers[i].price);
                    query.exec();
                }
            }
        }
        
        QMessageBox::information(this, "Succès", "Achat associé avec succès");
        emit purchaseAdded(userId);
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de l'association de l'achat");
    }
}

void AddPurchase::resetCombos() {
    userCombo->setCurrentIndex(-1);
    productCombo->setCurrentIndex(-1);
    for (QSpinBox* spin : flowerSpins) {
        spin->setValue(0);
    }
}

void AddPurchase::onProductChanged() {
    QString productName = productCombo->currentText();
    if (productName.startsWith("Handmade Bouquet")) {
        bouquetGroup->setVisible(true);
        updateBouquetPrice();
    } else {
        bouquetGroup->setVisible(false);
    }
}

void AddPurchase::updateBouquetPrice() {
    QVector<Flower> flowers = Flowers::getFlowers();
    double total = 0.0;
    
    for (int i = 0; i < flowers.size() && i < flowerSpins.size(); ++i) {
        total += flowerSpins[i]->value() * flowers[i].price;
    }
    
    int bouquetIndex = productCombo->findText("Handmade Bouquet", Qt::MatchStartsWith);
    if (bouquetIndex != -1) {
        productCombo->setItemText(bouquetIndex, QString("Handmade Bouquet (%1€)").arg(total));
    }
}