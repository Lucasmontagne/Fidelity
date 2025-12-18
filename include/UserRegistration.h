#ifndef USERREGISTRATION_H
#define USERREGISTRATION_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>

class UserRegistration : public QWidget {
    Q_OBJECT

public:
    UserRegistration(QWidget *parent = nullptr);

signals:
    void userAdded();

private slots:
    void registerUser();

private:
    QLineEdit *nameEdit;
    QLineEdit *emailEdit;
    QPushButton *registerButton;
};

#endif