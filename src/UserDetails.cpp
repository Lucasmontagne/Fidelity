#include "UserDetails.h"
#include "Database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QHeaderView>

UserDetails::UserDetails(QWidget *parent) : QWidget(parent) {
    QHBoxLayout *mainLayout = new QHBoxLayout;

    // Left side: User list
    QVBoxLayout *leftLayout = new QVBoxLayout;
    leftLayout->addWidget(new QLabel("Sélectionner un client :"));
    userList = new QListWidget;
    leftLayout->addWidget(userList);
    mainLayout->addLayout(leftLayout);

    // Right side: Purchase details
    QVBoxLayout *rightLayout = new QVBoxLayout;
    rightLayout->addWidget(new QLabel("Achats :"));
    purchaseTable = new QTableWidget;
    purchaseTable->setColumnCount(4);
    purchaseTable->setHorizontalHeaderLabels({"Produit", "Prix", "Date", "ID"});
    purchaseTable->horizontalHeader()->setStretchLastSection(true);
    rightLayout->addWidget(purchaseTable);

    totalLabel = new QLabel("Total: €0.00");
    rightLayout->addWidget(totalLabel);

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

        purchaseTable->setItem(row, 0, new QTableWidgetItem(productName));
        purchaseTable->setItem(row, 1, new QTableWidgetItem(QString("€%1").arg(price, 0, 'f', 2)));
        purchaseTable->setItem(row, 2, new QTableWidgetItem(date));
        purchaseTable->setItem(row, 3, new QTableWidgetItem(QString::number(purchaseId)));

        total += price;
        row++;
    }

    totalLabel->setText(QString("Total : €%1").arg(total, 0, 'f', 2));
}