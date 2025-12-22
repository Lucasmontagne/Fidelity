#include "AddPurchase.h"
#include "Database.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QMessageBox>
#include <QDateTime>
#include <QGroupBox>
#include <QFormLayout>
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
    bouquetForm = new QFormLayout;
    roseSpin = new QSpinBox;
    roseSpin->setRange(0, 100);
    bouquetForm->addRow("Roses:", roseSpin);

    tulipSpin = new QSpinBox;
    tulipSpin->setRange(0, 100);
    bouquetForm->addRow("Tulipes:", tulipSpin);

    lilySpin = new QSpinBox;
    lilySpin->setRange(0, 100);
    bouquetForm->addRow("Lys:", lilySpin);

    daisySpin = new QSpinBox;
    daisySpin->setRange(0, 100);
    bouquetForm->addRow("Marguerites:", daisySpin);

    orchidSpin = new QSpinBox;
    orchidSpin->setRange(0, 100);
    bouquetForm->addRow("Orchidées:", orchidSpin);

    bouquetGroup->setLayout(bouquetForm);
    layout->addWidget(bouquetGroup);
    bouquetGroup->setVisible(false);

    connect(roseSpin, qOverload<int>(&QSpinBox::valueChanged), this, &AddPurchase::updateBouquetPrice);
    connect(tulipSpin, qOverload<int>(&QSpinBox::valueChanged), this, &AddPurchase::updateBouquetPrice);
    connect(lilySpin, qOverload<int>(&QSpinBox::valueChanged), this, &AddPurchase::updateBouquetPrice);
    connect(daisySpin, qOverload<int>(&QSpinBox::valueChanged), this, &AddPurchase::updateBouquetPrice);
    connect(orchidSpin, qOverload<int>(&QSpinBox::valueChanged), this, &AddPurchase::updateBouquetPrice);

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
        double total = roseSpin->value() * 2.0 +
                       tulipSpin->value() * 1.5 +
                       lilySpin->value() * 3.0 +
                       daisySpin->value() * 1.0 +
                       orchidSpin->value() * 4.0;
        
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
            if (roseSpin->value() > 0) {
                query.prepare("INSERT INTO bouquet_compositions (purchase_id, flower_type, quantity, unit_price) VALUES (?, ?, ?, ?)");
                query.addBindValue(purchaseId);
                query.addBindValue("Roses");
                query.addBindValue(roseSpin->value());
                query.addBindValue(2.0);
                query.exec();
            }
            if (tulipSpin->value() > 0) {
                query.prepare("INSERT INTO bouquet_compositions (purchase_id, flower_type, quantity, unit_price) VALUES (?, ?, ?, ?)");
                query.addBindValue(purchaseId);
                query.addBindValue("Tulipes");
                query.addBindValue(tulipSpin->value());
                query.addBindValue(1.5);
                query.exec();
            }
            if (lilySpin->value() > 0) {
                query.prepare("INSERT INTO bouquet_compositions (purchase_id, flower_type, quantity, unit_price) VALUES (?, ?, ?, ?)");
                query.addBindValue(purchaseId);
                query.addBindValue("Lys");
                query.addBindValue(lilySpin->value());
                query.addBindValue(3.0);
                query.exec();
            }
            if (daisySpin->value() > 0) {
                query.prepare("INSERT INTO bouquet_compositions (purchase_id, flower_type, quantity, unit_price) VALUES (?, ?, ?, ?)");
                query.addBindValue(purchaseId);
                query.addBindValue("Marguerites");
                query.addBindValue(daisySpin->value());
                query.addBindValue(1.0);
                query.exec();
            }
            if (orchidSpin->value() > 0) {
                query.prepare("INSERT INTO bouquet_compositions (purchase_id, flower_type, quantity, unit_price) VALUES (?, ?, ?, ?)");
                query.addBindValue(purchaseId);
                query.addBindValue("Orchidées");
                query.addBindValue(orchidSpin->value());
                query.addBindValue(4.0);
                query.exec();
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
    roseSpin->setValue(0);
    tulipSpin->setValue(0);
    lilySpin->setValue(0);
    daisySpin->setValue(0);
    orchidSpin->setValue(0);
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
    double total = roseSpin->value() * 2.0 +
                   tulipSpin->value() * 1.5 +
                   lilySpin->value() * 3.0 +
                   daisySpin->value() * 1.0 +
                   orchidSpin->value() * 4.0;
    int bouquetIndex = productCombo->findText("Handmade Bouquet", Qt::MatchStartsWith);
    if (bouquetIndex != -1) {
        productCombo->setItemText(bouquetIndex, QString("Handmade Bouquet (%1€)").arg(total));
    }
}