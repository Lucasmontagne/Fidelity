#ifndef EDITDATA_H
#define EDITDATA_H

#include <QWidget>
#include <QTabWidget>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QComboBox>
#include <QDateEdit>

class EditData : public QWidget {
    Q_OBJECT

public:
    EditData(QWidget *parent = nullptr);

signals:
    void userDeleted();
    void productDeleted();
    void purchaseDeleted(int userId);

public slots:
    void loadUsers();
    void loadProducts();
    void loadPurchases();

private slots:
    void onUserSelected();
    void onProductSelected();
    void onPurchaseSelected();
    void saveUser();
    void saveProduct();
    void exportPurchase();
    void savePurchase();
    void deleteUser();
    void deleteProduct();
    void deletePurchase();
    void filterPurchases();
    void loadPurchases(QDate startDate, QDate endDate);

private:
    QTabWidget *editTabWidget;

    // User editing
    QListWidget *userList;
    QLineEdit *userNameEdit;
    QLineEdit *userEmailEdit;
    QPushButton *saveUserButton;
    QPushButton *deleteUserButton;

    // Product editing
    QListWidget *productList;
    QLineEdit *productNameEdit;
    QLineEdit *productPriceEdit;
    QPushButton *saveProductButton;
    QPushButton *deleteProductButton;

    // Purchase editing
    QTableWidget *purchaseTable;
    QComboBox *editUserCombo;
    QComboBox *editProductCombo;
    QLineEdit *editDateEdit;
    QDateEdit *startDateEdit;
    QDateEdit *endDateEdit;
    QPushButton *filterPurchasesButton;
    QPushButton *exportPurchaseButton;
    QPushButton *savePurchaseButton;
    QPushButton *deletePurchaseButton;
};

#endif