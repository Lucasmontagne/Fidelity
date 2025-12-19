#ifndef ADDPURCHASE_H
#define ADDPURCHASE_H

#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QGroupBox>
#include <QFormLayout>
#include <QSpinBox>

class AddPurchase : public QWidget {
    Q_OBJECT

public:
    AddPurchase(QWidget *parent = nullptr);

signals:
    void purchaseAdded(int userId);

public slots:
    void loadUsers();
    void loadProducts();
    void resetCombos();

private slots:
    void addPurchase();
    void onProductChanged();
    void updateBouquetPrice();

private:
    QComboBox *userCombo;
    QComboBox *productCombo;
    QPushButton *addButton;
    QGroupBox *bouquetGroup;
    QFormLayout *bouquetForm;
    QSpinBox *roseSpin;
    QSpinBox *tulipSpin;
    QSpinBox *lilySpin;
    QSpinBox *daisySpin;
    QSpinBox *orchidSpin;
};

#endif