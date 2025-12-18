#ifndef PRODUCTREGISTRATION_H
#define PRODUCTREGISTRATION_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>

class ProductRegistration : public QWidget {
    Q_OBJECT

public:
    ProductRegistration(QWidget *parent = nullptr);

signals:
    void productAdded();

private slots:
    void registerProduct();

private:
    QLineEdit *nameEdit;
    QLineEdit *priceEdit;
    QPushButton *registerButton;
};

#endif