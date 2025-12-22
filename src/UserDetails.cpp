#include "UserDetails.h"
#include "Database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QHeaderView>

UserDetails::UserDetails(QWidget *parent) : QWidget(parent) {
    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    // Left side: User list
    QVBoxLayout *leftLayout = new QVBoxLayout;
    leftLayout->setSpacing(10);

    QLabel *userTitleLabel = new QLabel("Clients enregistrés");
    userTitleLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #333;");
    leftLayout->addWidget(userTitleLabel);

    QLabel *selectLabel = new QLabel("Sélectionner un client :");
    selectLabel->setStyleSheet("font-weight: bold;");
    leftLayout->addWidget(selectLabel);

    userList = new QListWidget;
    userList->setStyleSheet(
        "QListWidget { border: 1px solid #ccc; border-radius: 4px; background-color: white; }"
        "QListWidget::item { padding: 8px; border-bottom: 1px solid #eee; }"
        "QListWidget::item:selected { background-color: #e3f2fd; color: #1976D2; }"
        "QListWidget::item:hover { background-color: #f5f5f5; }"
    );
    userList->setMinimumWidth(250);
    leftLayout->addWidget(userList);

    mainLayout->addLayout(leftLayout);

    // Right side: Purchase details
    QVBoxLayout *rightLayout = new QVBoxLayout;
    rightLayout->setSpacing(10);

    QLabel *purchaseTitleLabel = new QLabel("Historique des achats");
    purchaseTitleLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #333;");
    rightLayout->addWidget(purchaseTitleLabel);

    QLabel *purchasesLabel = new QLabel("Achats du client sélectionné :");
    purchasesLabel->setStyleSheet("font-weight: bold;");
    rightLayout->addWidget(purchasesLabel);

    purchaseTable = new QTableWidget;
    purchaseTable->setColumnCount(4);
    purchaseTable->setHorizontalHeaderLabels({"Produit", "Prix (€)", "Date", "ID Achat"});
    purchaseTable->horizontalHeader()->setStretchLastSection(true);
    purchaseTable->setStyleSheet(
        "QTableWidget { border: 1px solid #ccc; border-radius: 4px; background-color: white; gridline-color: #ddd; }"
        "QHeaderView::section { background-color: #f5f5f5; padding: 8px; border: 1px solid #ccc; font-weight: bold; }"
        "QTableWidget::item { padding: 8px; border-bottom: 1px solid #eee; }"
        "QTableWidget::item:selected { background-color: #e3f2fd; color: #1976D2; }"
    );
    purchaseTable->setAlternatingRowColors(true);
    purchaseTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    rightLayout->addWidget(purchaseTable);

    totalLabel = new QLabel("Total dépensé : €0.00");
    totalLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #4CAF50; margin-top: 10px;");
    rightLayout->addWidget(totalLabel);

    rightLayout->addStretch();

    mainLayout->addLayout(rightLayout);

    setLayout(mainLayout);

    loadUsers();

    connect(userList, &QListWidget::currentRowChanged, this, &UserDetails::onUserSelected);
}

void UserDetails::loadUsers() {
    userList->clear();
    QSqlQuery query(Database::qdb());
    query.exec("SELECT id, name, email FROM users");
    while (query.next()) {
        int id = query.value(0).toInt();
        QString name = query.value(1).toString();
        QString email = query.value(2).toString();
        QListWidgetItem *item = new QListWidgetItem(QString("%1 (%2)").arg(name, email));
        item->setData(Qt::UserRole, id);
        userList->addItem(item);
    }
}

void UserDetails::onUserSelected() {
    QListWidgetItem *item = userList->currentItem();
    if (item) {
        int userId = item->data(Qt::UserRole).toInt();
        loadPurchases(userId);
    }
}

void UserDetails::loadPurchases(int userId) {
    purchaseTable->setRowCount(0);
    double total = 0.0;

    QSqlQuery query(Database::qdb());
    query.prepare("SELECT p.name, p.price, pur.date, pur.id FROM purchases pur "
                  "JOIN products p ON pur.product_id = p.id "
                  "WHERE pur.user_id = ? ORDER BY pur.date DESC");
    query.addBindValue(userId);
    query.exec();

    int row = 0;
    while (query.next()) {
        purchaseTable->insertRow(row);
        QString productName = query.value(0).toString();
        double price = query.value(1).toDouble();
        QString date = query.value(2).toString();
        int purchaseId = query.value(3).toInt();

        // For handmade bouquets, calculate price from compositions
        if (productName == "Handmade Bouquet") {
            QSqlQuery compQuery(Database::qdb());
            compQuery.prepare("SELECT quantity, unit_price FROM bouquet_compositions WHERE purchase_id = ?");
            compQuery.addBindValue(purchaseId);
            compQuery.exec();
            price = 0.0;
            while (compQuery.next()) {
                int quantity = compQuery.value(0).toInt();
                double unitPrice = compQuery.value(1).toDouble();
                price += quantity * unitPrice;
            }
        }

        purchaseTable->setItem(row, 0, new QTableWidgetItem(productName));
        purchaseTable->setItem(row, 1, new QTableWidgetItem(QString("€%1").arg(price, 0, 'f', 2)));
        purchaseTable->setItem(row, 2, new QTableWidgetItem(date));
        purchaseTable->setItem(row, 3, new QTableWidgetItem(QString::number(purchaseId)));

        total += price;
        row++;
    }

    totalLabel->setText(QString("Total dépensé : €%1").arg(total, 0, 'f', 2));
}

void UserDetails::selectUser(int userId) {
    for (int i = 0; i < userList->count(); ++i) {
        QListWidgetItem *item = userList->item(i);
        if (item->data(Qt::UserRole).toInt() == userId) {
            userList->setCurrentRow(i);
            break;
        }
    }
}

int UserDetails::getSelectedUserId() const {
    QListWidgetItem *item = userList->currentItem();
    return item ? item->data(Qt::UserRole).toInt() : -1;
}

void UserDetails::refreshCurrentPurchases() {
    if (userList->currentItem()) {
        onUserSelected();
    }
}