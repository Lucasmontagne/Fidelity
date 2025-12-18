#ifndef ADDPURCHASE_H
#define ADDPURCHASE_H

#include <QWidget>
#include <QComboBox>
#include <QPushButton>

class AddPurchase : public QWidget {
    Q_OBJECT

public:
    AddPurchase(QWidget *parent = nullptr);

signals:
    void purchaseAdded(int userId);

private slots:
    void addPurchase();
    void loadUsers();
    void loadProducts();

private:
    QComboBox *userCombo;
    QComboBox *productCombo;
    QPushButton *addButton;
};

#endif