#include "EditData.h"
#include "Database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QMessageBox>
#include <QHeaderView>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>
#ifdef HAS_PRINT_SUPPORT
#include <QPrinter>
#include <QPainter>
#include <QTextDocument>
#endif


EditData::EditData(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(20, 20, 20, 20);

    QLabel *titleLabel = new QLabel("Modifier les données");
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #333;");
    mainLayout->addWidget(titleLabel);

    editTabWidget = new QTabWidget;
    editTabWidget->setStyleSheet(
        "QTabWidget::pane { border: 1px solid #cccccc; background-color: white; }"
        "QTabBar::tab { background-color: #e0e0e0; padding: 10px 20px; margin-right: 2px; border-radius: 5px 5px 0 0; }"
        "QTabBar::tab:selected { background-color: white; font-weight: bold; }"
    );

    // User editing tab
    QWidget *userTab = new QWidget;
    QHBoxLayout *userLayout = new QHBoxLayout(userTab);

    QVBoxLayout *userListLayout = new QVBoxLayout;
    userListLayout->addWidget(new QLabel("Clients :"));
    userList = new QListWidget;
    userList->setStyleSheet(
        "QListWidget { border: 1px solid #ccc; border-radius: 4px; background-color: white; }"
        "QListWidget::item { padding: 8px; border-bottom: 1px solid #eee; }"
        "QListWidget::item:selected { background-color: #e3f2fd; color: #1976D2; }"
        "QListWidget::item:hover { background-color: #f5f5f5; }"
    );
    userListLayout->addWidget(userList);
    userLayout->addLayout(userListLayout);

    QVBoxLayout *userEditLayout = new QVBoxLayout;
    userEditLayout->addWidget(new QLabel("Modifier le client :"));
    userEditLayout->addWidget(new QLabel("Nom :"));
    userNameEdit = new QLineEdit;
    userNameEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    userEditLayout->addWidget(userNameEdit);
    userEditLayout->addWidget(new QLabel("Email :"));
    userEmailEdit = new QLineEdit;
    userEmailEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    userEditLayout->addWidget(userEmailEdit);
    userEditLayout->addStretch();

    // Purchase editing tab
    QWidget *purchaseTab = new QWidget;
    QVBoxLayout *purchaseLayout = new QVBoxLayout(purchaseTab);

    // Date range selection
    QHBoxLayout *dateRangeLayout = new QHBoxLayout;
    dateRangeLayout->addWidget(new QLabel("Du :"));
    startDateEdit = new QDateEdit;
    startDateEdit->setDate(QDate::currentDate().addDays(-30)); // Default to last 30 days
    startDateEdit->setCalendarPopup(true);
    startDateEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    dateRangeLayout->addWidget(startDateEdit);
    dateRangeLayout->addWidget(new QLabel("Au :"));
    endDateEdit = new QDateEdit;
    endDateEdit->setDate(QDate::currentDate());
    endDateEdit->setCalendarPopup(true);
    endDateEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    dateRangeLayout->addWidget(endDateEdit);
    filterPurchasesButton = new QPushButton("Filtrer");
    filterPurchasesButton->setStyleSheet(
        "QPushButton { background-color: #2196F3; color: white; padding: 8px 16px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #1976D2; }"
    );
    dateRangeLayout->addWidget(filterPurchasesButton);
    dateRangeLayout->addStretch();
    purchaseLayout->addLayout(dateRangeLayout);

    purchaseLayout->addWidget(new QLabel("Achats :"));
    purchaseTable = new QTableWidget;
    purchaseTable->setColumnCount(5);
    purchaseTable->setHorizontalHeaderLabels({"ID", "Client", "Article", "Date", "Prix"});
    purchaseTable->horizontalHeader()->setStretchLastSection(true);
    purchaseTable->setStyleSheet(
        "QTableWidget { border: 1px solid #ccc; border-radius: 4px; background-color: white; gridline-color: #ddd; }"
        "QHeaderView::section { background-color: #f5f5f5; padding: 8px; border: 1px solid #ccc; font-weight: bold; }"
        "QTableWidget::item { padding: 8px; border-bottom: 1px solid #eee; }"
        "QTableWidget::item:selected { background-color: #e3f2fd; color: #1976D2; }"
    );
    purchaseTable->setAlternatingRowColors(true);
    purchaseTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    purchaseLayout->addWidget(purchaseTable);

    QHBoxLayout *purchaseEditLayout = new QHBoxLayout;
    purchaseEditLayout->addWidget(new QLabel("Client :"));
    editUserCombo = new QComboBox;
    editUserCombo->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    purchaseEditLayout->addWidget(editUserCombo);
    purchaseEditLayout->addWidget(new QLabel("Article :"));
    editProductCombo = new QComboBox;
    editProductCombo->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    purchaseEditLayout->addWidget(editProductCombo);
    purchaseEditLayout->addWidget(new QLabel("Date :"));
    editDateEdit = new QLineEdit;
    editDateEdit->setPlaceholderText("YYYY-MM-DD HH:MM:SS");
    editDateEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    purchaseEditLayout->addWidget(editDateEdit);

    QHBoxLayout *purchaseButtonLayout = new QHBoxLayout;
    exportPurchaseButton = new QPushButton("Exporter");
    exportPurchaseButton->setStyleSheet(
        "QPushButton { background-color: #1fc960; color: white; padding: 8px 16px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #168b55; }"
    );
    savePurchaseButton = new QPushButton("Sauvegarder");
    savePurchaseButton->setStyleSheet(
        "QPushButton { background-color: #FF9800; color: white; padding: 8px 16px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #F57C00; }"
    );
    deletePurchaseButton = new QPushButton("Supprimer");
    deletePurchaseButton->setStyleSheet(
        "QPushButton { background-color: #f44336; color: white; padding: 8px 16px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #da190b; }"
    );
    purchaseButtonLayout->addWidget(exportPurchaseButton);
    purchaseButtonLayout->addWidget(savePurchaseButton);
    purchaseButtonLayout->addWidget(deletePurchaseButton);
    purchaseLayout->addLayout(purchaseEditLayout);
    purchaseLayout->addLayout(purchaseButtonLayout);

    editTabWidget->addTab(purchaseTab, "Achats");

    QHBoxLayout *userButtonLayout = new QHBoxLayout;
    saveUserButton = new QPushButton("Sauvegarder");
    saveUserButton->setStyleSheet(
        "QPushButton { background-color: #4CAF50; color: white; padding: 8px 16px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #45a049; }"
    );
    deleteUserButton = new QPushButton("Supprimer");
    deleteUserButton->setStyleSheet(
        "QPushButton { background-color: #f44336; color: white; padding: 8px 16px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #da190b; }"
    );
    userButtonLayout->addWidget(saveUserButton);
    userButtonLayout->addWidget(deleteUserButton);
    userEditLayout->addLayout(userButtonLayout);

    userLayout->addLayout(userEditLayout);
    editTabWidget->addTab(userTab, "Clients");

    // Product editing tab
    QWidget *productTab = new QWidget;
    QHBoxLayout *productLayout = new QHBoxLayout(productTab);

    QVBoxLayout *productListLayout = new QVBoxLayout;
    productListLayout->addWidget(new QLabel("Articles :"));
    productList = new QListWidget;
    productList->setStyleSheet(
        "QListWidget { border: 1px solid #ccc; border-radius: 4px; background-color: white; }"
        "QListWidget::item { padding: 8px; border-bottom: 1px solid #eee; }"
        "QListWidget::item:selected { background-color: #e3f2fd; color: #1976D2; }"
        "QListWidget::item:hover { background-color: #f5f5f5; }"
    );
    productListLayout->addWidget(productList);
    productLayout->addLayout(productListLayout);

    QVBoxLayout *productEditLayout = new QVBoxLayout;
    productEditLayout->addWidget(new QLabel("Modifier l'article :"));
    productEditLayout->addWidget(new QLabel("Nom :"));
    productNameEdit = new QLineEdit;
    productNameEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    productEditLayout->addWidget(productNameEdit);
    productEditLayout->addWidget(new QLabel("Prix (€) :"));
    productPriceEdit = new QLineEdit;
    productPriceEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    productEditLayout->addWidget(productPriceEdit);
    productEditLayout->addStretch();

    QHBoxLayout *productButtonLayout = new QHBoxLayout;
    saveProductButton = new QPushButton("Sauvegarder");
    saveProductButton->setStyleSheet(
        "QPushButton { background-color: #2196F3; color: white; padding: 8px 16px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #1976D2; }"
    );
    deleteProductButton = new QPushButton("Supprimer");
    deleteProductButton->setStyleSheet(
        "QPushButton { background-color: #f44336; color: white; padding: 8px 16px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #da190b; }"
    );
    productButtonLayout->addWidget(saveProductButton);
    productButtonLayout->addWidget(deleteProductButton);
    productEditLayout->addLayout(productButtonLayout);

    productLayout->addLayout(productEditLayout);
    editTabWidget->addTab(productTab, "Articles");

    mainLayout->addWidget(editTabWidget);
    setLayout(mainLayout);

    loadUsers();
    loadProducts();
    loadPurchases();

    connect(userList, &QListWidget::currentRowChanged, this, &EditData::onUserSelected);
    connect(productList, &QListWidget::currentRowChanged, this, &EditData::onProductSelected);
    connect(purchaseTable, &QTableWidget::currentCellChanged, this, &EditData::onPurchaseSelected);
    connect(saveUserButton, &QPushButton::clicked, this, &EditData::saveUser);
    connect(deleteUserButton, &QPushButton::clicked, this, &EditData::deleteUser);
    connect(saveProductButton, &QPushButton::clicked, this, &EditData::saveProduct);
    connect(deleteProductButton, &QPushButton::clicked, this, &EditData::deleteProduct);
    connect(exportPurchaseButton, &QPushButton::clicked, this, &EditData::exportPurchase);
    connect(savePurchaseButton, &QPushButton::clicked, this, &EditData::savePurchase);
    connect(deletePurchaseButton, &QPushButton::clicked, this, &EditData::deletePurchase);
    connect(filterPurchasesButton, &QPushButton::clicked, this, &EditData::filterPurchases);
}

void EditData::loadUsers() {
    userList->clear();
    editUserCombo->clear();
    QSqlQuery query(Database::qdb());
    query.exec("SELECT id, name, email FROM users");
    while (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        QString email = query.value(2).toString();
        QListWidgetItem *item = new QListWidgetItem(QString("%1 (%2)").arg(name, email));
        item->setData(Qt::UserRole, id);
        userList->addItem(item);
        editUserCombo->addItem(QString("%1 (%2)").arg(name, email), id);
    }
}

void EditData::loadProducts() {
    productList->clear();
    editProductCombo->clear();
    QSqlQuery query(Database::qdb());
    query.exec("SELECT id, name, price FROM products");
    while (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        double price = query.value(2).toDouble();
        QListWidgetItem *item = new QListWidgetItem(QString("%1 - €%2").arg(name).arg(price, 0, 'f', 2));
        item->setData(Qt::UserRole, id);
        productList->addItem(item);
        editProductCombo->addItem(QString("%1 - €%2").arg(name).arg(price, 0, 'f', 2), id);
    }
}

void EditData::loadPurchases() {
    QDate startDate = startDateEdit->date();
    QDate endDate = endDateEdit->date();
    loadPurchases(startDate, endDate);
}

void EditData::loadPurchases(QDate startDate, QDate endDate) {
    purchaseTable->setRowCount(0);
    QSqlQuery query(Database::qdb());
    query.prepare("SELECT pur.id, u.name, p.name, pur.date, p.price FROM purchases pur "
                  "JOIN users u ON pur.user_id = u.id "
                  "JOIN products p ON pur.product_id = p.id "
                  "WHERE substr(pur.date, 1, 10) >= ? AND substr(pur.date, 1, 10) <= ? "
                  "ORDER BY pur.date DESC");
    query.addBindValue(startDate.toString("yyyy-MM-dd"));
    query.addBindValue(endDate.toString("yyyy-MM-dd"));
    query.exec();
    int row = 0;
    while (query.next()) {
        purchaseTable->insertRow(row);
        int id = query.value(0).toInt();
        QString userName = query.value(1).toString();
        QString productName = query.value(2).toString();
        QString date = query.value(3).toString();
        double price = query.value(4).toDouble();

        // For handmade bouquets, calculate price from compositions
        if (productName == "Bouquet") {
            QSqlQuery compQuery(Database::qdb());
            compQuery.prepare("SELECT quantity, unit_price FROM bouquet_compositions WHERE purchase_id = ?");
            compQuery.addBindValue(id);
            compQuery.exec();
            price = 0.0;
            while (compQuery.next()) {
                int quantity = compQuery.value(0).toInt();
                double unitPrice = compQuery.value(1).toDouble();
                price += quantity * unitPrice;
            }
        }

        purchaseTable->setItem(row, 0, new QTableWidgetItem(QString::number(id)));
        purchaseTable->setItem(row, 1, new QTableWidgetItem(userName));
        purchaseTable->setItem(row, 2, new QTableWidgetItem(productName));
        purchaseTable->setItem(row, 3, new QTableWidgetItem(date));
        purchaseTable->setItem(row, 4, new QTableWidgetItem(QString("€%1").arg(price, 0, 'f', 2)));

        row++;
    }
}

void EditData::filterPurchases() {
    loadPurchases();
}

void EditData::onUserSelected() {
    QListWidgetItem *item = userList->currentItem();
    if (item) {
        int userId = item->data(Qt::UserRole).toInt();
        QSqlQuery query(Database::qdb());
        query.prepare("SELECT name, email FROM users WHERE id = ?");
        query.addBindValue(userId);
        if (query.exec() && query.next()) {
            userNameEdit->setText(query.value(0).toString());
            userEmailEdit->setText(query.value(1).toString());
        }
    }
}

void EditData::onProductSelected() {
    QListWidgetItem *item = productList->currentItem();
    if (item) {
        int productId = item->data(Qt::UserRole).toInt();
        QSqlQuery query(Database::qdb());
        query.prepare("SELECT name, price FROM products WHERE id = ?");
        query.addBindValue(productId);
        if (query.exec() && query.next()) {
            productNameEdit->setText(query.value(0).toString());
            productPriceEdit->setText(QString::number(query.value(1).toDouble(), 'f', 2));
        }
    }
}

void EditData::onPurchaseSelected() {
    int row = purchaseTable->currentRow();
    if (row >= 0) {
        int purchaseId = purchaseTable->item(row, 0)->text().toInt();
        QSqlQuery query(Database::qdb());
        query.prepare("SELECT user_id, product_id, date FROM purchases WHERE id = ?");
        query.addBindValue(purchaseId);
        if (query.exec() && query.next()) {
            int userId = query.value(0).toInt();
            int productId = query.value(1).toInt();
            QString date = query.value(2).toString();

            editUserCombo->setCurrentIndex(editUserCombo->findData(userId));
            editProductCombo->setCurrentIndex(editProductCombo->findData(productId));
            editDateEdit->setText(date);
        }
    }
}

void EditData::saveUser() {
    QListWidgetItem *item = userList->currentItem();
    if (!item) return;

    int userId = item->data(Qt::UserRole).toInt();
    QString name = userNameEdit->text();
    QString email = userEmailEdit->text();

    if (name.isEmpty() || email.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs");
        return;
    }

    QSqlQuery query(Database::qdb());
    query.prepare("UPDATE users SET name = ?, email = ? WHERE id = ?");
    query.addBindValue(name);
    query.addBindValue(email);
    query.addBindValue(userId);

    if (query.exec()) {
        QMessageBox::information(this, "Succès", "Client modifié avec succès");
        loadUsers();
        loadPurchases(); // Refresh purchases as user names might change
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de la modification du client");
    }
}

void EditData::deleteUser() {
    QListWidgetItem *item = userList->currentItem();
    if (!item) return;

    int userId = item->data(Qt::UserRole).toInt();

    if (QMessageBox::question(this, "Confirmation", "Êtes-vous sûr de vouloir supprimer ce client et tous ses achats ?") != QMessageBox::Yes) {
        return;
    }

    QSqlQuery query(Database::qdb());
    query.prepare("DELETE FROM purchases WHERE user_id = ?");
    query.addBindValue(userId);
    query.exec();

    query.prepare("DELETE FROM users WHERE id = ?");
    query.addBindValue(userId);

    if (query.exec()) {
        QMessageBox::information(this, "Succès", "Client supprimé avec succès");
        loadUsers();
        loadPurchases();
        emit userDeleted();
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de la suppression du client");
    }
}

void EditData::exportPurchase() {
    // Select folder for export
    QString folderPath = QFileDialog::getExistingDirectory(this, "Sélectionner le dossier d'export");
    if (folderPath.isEmpty()) {
        return;
    }

    QDate startDate = startDateEdit->date();
    QDate endDate = endDateEdit->date();
    QString dateRange = QString("%1 à %2").arg(startDate.toString("yyyy-MM-dd"), endDate.toString("yyyy-MM-dd"));

    // Get purchases for the selected date range
    QSqlQuery query(Database::qdb());
    query.prepare("SELECT pur.id, u.name, p.name, pur.date FROM purchases pur "
                  "JOIN users u ON pur.user_id = u.id "
                  "JOIN products p ON pur.product_id = p.id "
                  "WHERE substr(pur.date, 1, 10) >= ? AND substr(pur.date, 1, 10) <= ? ORDER BY pur.date");
    query.addBindValue(startDate.toString("yyyy-MM-dd"));
    query.addBindValue(endDate.toString("yyyy-MM-dd"));
    query.exec();

    if (!query.first()) {
        QMessageBox::information(this, "Information", QString("Aucun achat trouvé pour la période %1").arg(dateRange));
        return;
    }

    query.previous(); // Go back to before first

    // Prepare data
    QString csvData = "ID Achat;Client;Article;Date;Prix\n";
    QString htmlData = "<h1>Achats du " + dateRange + "</h1><table border='1'><tr><th>ID Achat</th><th>Client</th><th>Article</th><th>Date</th><th>Prix</th></tr>";

    QLocale locale = QLocale::system();

    double total = 0.0;
    while (query.next()) {
        int purchaseId = query.value(0).toInt();
        QString userName = query.value(1).toString();
        QString productName = query.value(2).toString();
        QString date = query.value(3).toString();

        double price = 0.0;
        if (productName == "Bouquet") {
            QSqlQuery compQuery(Database::qdb());
            compQuery.prepare("SELECT quantity, unit_price FROM bouquet_compositions WHERE purchase_id = ?");
            compQuery.addBindValue(purchaseId);
            compQuery.exec();
            while (compQuery.next()) {
                int quantity = compQuery.value(0).toInt();
                double unitPrice = compQuery.value(1).toDouble();
                price += quantity * unitPrice;
            }
        } else {
            // For regular products, get price from products table
            QSqlQuery priceQuery(Database::qdb());
            priceQuery.prepare("SELECT price FROM products WHERE name = ?");
            priceQuery.addBindValue(productName);
            priceQuery.exec();
            if (priceQuery.next()) {
                price = priceQuery.value(0).toDouble();
            }
        }

        csvData += QString("%1;%2;%3;%4;%5\n").arg(purchaseId).arg(userName).arg(productName).arg(date).arg(locale.toString(price, 'f', 2));
        htmlData += QString("<tr><td>%1</td><td>%2</td><td>%3</td><td>%4</td><td>€%5</td></tr>").arg(purchaseId).arg(userName).arg(productName).arg(date).arg(price, 0, 'f', 2);
        total += price;
    }

    htmlData += QString("<tr><td colspan='4'><b>Total</b></td><td><b>€%1</b></td></tr></table>").arg(total, 0, 'f', 2);

    // Export CSV
    QString dateRangeFile = QString("%1_%2").arg(startDate.toString("yyyy-MM-dd"), endDate.toString("yyyy-MM-dd"));
    QString csvFileName = folderPath + "/achats_" + dateRangeFile + ".csv";
    QFile csvFile(csvFileName);
    if (csvFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&csvFile);
        out << csvData;
        csvFile.close();
        QMessageBox::information(this, "Succès", QString("Export CSV terminé\nFichier: %1").arg(csvFileName));
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de l'exportation CSV");
    }
}

void EditData::saveProduct() {
    QListWidgetItem *item = productList->currentItem();
    if (!item) return;

    int productId = item->data(Qt::UserRole).toInt();
    QString name = productNameEdit->text();
    double price = productPriceEdit->text().toDouble();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez entrer un nom valide");
        return;
    }

    QSqlQuery query(Database::qdb());
    query.prepare("UPDATE products SET name = ?, price = ? WHERE id = ?");
    query.addBindValue(name);
    query.addBindValue(price);
    query.addBindValue(productId);

    if (query.exec()) {
        QMessageBox::information(this, "Succès", "Article modifié avec succès");
        loadProducts();
        loadPurchases(); // Refresh purchases as product names/prices might change
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de la modification de l'article");
    }
}

void EditData::deleteProduct() {
    QListWidgetItem *item = productList->currentItem();
    if (!item) return;

    int productId = item->data(Qt::UserRole).toInt();

    if (QMessageBox::question(this, "Confirmation", "Êtes-vous sûr de vouloir supprimer cet article et tous les achats associés ?") != QMessageBox::Yes) {
        return;
    }

    QSqlQuery query(Database::qdb());
    query.prepare("DELETE FROM purchases WHERE product_id = ?");
    query.addBindValue(productId);
    query.exec();

    query.prepare("DELETE FROM products WHERE id = ?");
    query.addBindValue(productId);

    if (query.exec()) {
        QMessageBox::information(this, "Succès", "Article supprimé avec succès");
        loadProducts();
        loadPurchases();
        emit productDeleted();
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de la suppression de l'article");
    }
}

void EditData::savePurchase() {
    int row = purchaseTable->currentRow();
    if (row < 0) return;

    int purchaseId = purchaseTable->item(row, 0)->text().toInt();
    int userId = editUserCombo->currentData().toInt();
    int productId = editProductCombo->currentData().toInt();
    QString date = editDateEdit->text();

    if (userId == 0 || productId == 0 || date.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un client, un article et entrer une date");
        return;
    }

    QSqlQuery query(Database::qdb());
    query.prepare("UPDATE purchases SET user_id = ?, product_id = ?, date = ? WHERE id = ?");
    query.addBindValue(userId);
    query.addBindValue(productId);
    query.addBindValue(date);
    query.addBindValue(purchaseId);

    if (query.exec()) {
        QMessageBox::information(this, "Succès", "Achat modifié avec succès");
        loadPurchases();
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de la modification de l'achat");
    }
}

void EditData::deletePurchase() {
    int row = purchaseTable->currentRow();
    if (row < 0) return;

    int purchaseId = purchaseTable->item(row, 0)->text().toInt();
    int userId = editUserCombo->currentData().toInt();

    if (QMessageBox::question(this, "Confirmation", "Êtes-vous sûr de vouloir supprimer cet achat ?") != QMessageBox::Yes) {
        return;
    }

    QSqlQuery query(Database::qdb());
    
    // Delete bouquet compositions first
    query.prepare("DELETE FROM bouquet_compositions WHERE purchase_id = ?");
    query.addBindValue(purchaseId);
    query.exec();
    
    // Then delete the purchase
    query.prepare("DELETE FROM purchases WHERE id = ?");
    query.addBindValue(purchaseId);

    if (query.exec()) {
        QMessageBox::information(this, "Succès", "Achat supprimé avec succès");
        loadPurchases();
        emit purchaseDeleted(userId);
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de la suppression de l'achat");
    }
}