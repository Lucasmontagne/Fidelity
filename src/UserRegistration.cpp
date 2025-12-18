#include "UserRegistration.h"
#include "Database.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QMessageBox>

UserRegistration::UserRegistration(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout;
    layout->addWidget(new QLabel("Nom du client :"));
    nameEdit = new QLineEdit;
    layout->addWidget(nameEdit);
    layout->addWidget(new QLabel("Email :"));
    emailEdit = new QLineEdit;
    layout->addWidget(emailEdit);
    registerButton = new QPushButton("Enregistrer");
    connect(registerButton, &QPushButton::clicked, this, &UserRegistration::registerUser);
    layout->addWidget(registerButton);
    setLayout(layout);
}

void UserRegistration::registerUser() {
    QString name = nameEdit->text();
    QString email = emailEdit->text();
    if (name.isEmpty() || email.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please fill all fields");
        return;
    }

    QSqlQuery query(Database::qdb());
    query.prepare("INSERT INTO users (name, email) VALUES (?, ?)");
    query.addBindValue(name);
    query.addBindValue(email);
    if (query.exec()) {
        QMessageBox::information(this, "Success", "User registered");
        nameEdit->clear();
        emailEdit->clear();
    } else {
        QMessageBox::warning(this, "Error", "Failed to register user");
    }
}