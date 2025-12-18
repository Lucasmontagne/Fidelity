#include "UserRegistration.h"
#include "Database.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QMessageBox>

UserRegistration::UserRegistration(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout;
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(15);

    QLabel *titleLabel = new QLabel("Enregistrer un nouveau client");
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #333;");
    layout->addWidget(titleLabel);

    layout->addSpacing(10);

    QLabel *nameLabel = new QLabel("Nom du client :");
    nameLabel->setStyleSheet("font-weight: bold;");
    layout->addWidget(nameLabel);

    nameEdit = new QLineEdit;
    nameEdit->setPlaceholderText("Entrez le nom complet");
    nameEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    layout->addWidget(nameEdit);

    QLabel *emailLabel = new QLabel("Email :");
    emailLabel->setStyleSheet("font-weight: bold;");
    layout->addWidget(emailLabel);

    emailEdit = new QLineEdit;
    emailEdit->setPlaceholderText("exemple@email.com");
    emailEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    layout->addWidget(emailEdit);

    layout->addSpacing(20);

    registerButton = new QPushButton("Enregistrer le client");
    registerButton->setStyleSheet(
        "QPushButton { background-color: #4CAF50; color: white; padding: 10px 20px; border: none; border-radius: 5px; font-size: 14px; }"
        "QPushButton:hover { background-color: #45a049; }"
        "QPushButton:pressed { background-color: #3e8e41; }"
    );
    connect(registerButton, &QPushButton::clicked, this, &UserRegistration::registerUser);
    layout->addWidget(registerButton);

    layout->addStretch();

    setLayout(layout);
}

void UserRegistration::registerUser() {
    QString name = nameEdit->text();
    QString email = emailEdit->text();
    if (name.isEmpty() || email.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir tous les champs");
        return;
    }

    QSqlQuery query(Database::qdb());
    query.prepare("INSERT INTO users (name, email) VALUES (?, ?)");
    query.addBindValue(name);
    query.addBindValue(email);
    if (query.exec()) {
        QMessageBox::information(this, "Succès", "Client enregistré avec succès");
        nameEdit->clear();
        emailEdit->clear();
        emit userAdded();
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de l'enregistrement du client");
    }
}