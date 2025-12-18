#include "ProductRegistration.h"
#include "Database.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QSqlQuery>
#include <QMessageBox>

ProductRegistration::ProductRegistration(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout;
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(15);

    QLabel *titleLabel = new QLabel("Enregistrer un nouvel article");
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #333;");
    layout->addWidget(titleLabel);

    layout->addSpacing(10);

    QLabel *nameLabel = new QLabel("Nom du produit :");
    nameLabel->setStyleSheet("font-weight: bold;");
    layout->addWidget(nameLabel);

    nameEdit = new QLineEdit;
    nameEdit->setPlaceholderText("Entrez le nom du produit");
    nameEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    layout->addWidget(nameEdit);

    QLabel *priceLabel = new QLabel("Prix (€) :");
    priceLabel->setStyleSheet("font-weight: bold;");
    layout->addWidget(priceLabel);

    priceEdit = new QLineEdit;
    priceEdit->setPlaceholderText("0.00");
    priceEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    layout->addWidget(priceEdit);

    layout->addSpacing(20);

    registerButton = new QPushButton("Enregistrer l'article");
    registerButton->setStyleSheet(
        "QPushButton { background-color: #2196F3; color: white; padding: 10px 20px; border: none; border-radius: 5px; font-size: 14px; }"
        "QPushButton:hover { background-color: #1976D2; }"
        "QPushButton:pressed { background-color: #1565C0; }"
    );
    connect(registerButton, &QPushButton::clicked, this, &ProductRegistration::registerProduct);
    layout->addWidget(registerButton);

    layout->addStretch();

    setLayout(layout);
}

void ProductRegistration::registerProduct() {
    QString name = nameEdit->text();
    QString priceStr = priceEdit->text();
    bool ok;
    double price = priceStr.toDouble(&ok);
    if (name.isEmpty() || !ok) {
        QMessageBox::warning(this, "Erreur", "Veuillez entrer un nom et un prix valides");
        return;
    }

    QSqlQuery query(Database::qdb());
    query.prepare("INSERT INTO products (name, price) VALUES (?, ?)");
    query.addBindValue(name);
    query.addBindValue(price);
    if (query.exec()) {
        QMessageBox::information(this, "Succès", "Article enregistré avec succès");
        nameEdit->clear();
        priceEdit->clear();
        emit productAdded();
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de l'enregistrement de l'article");
    }
}