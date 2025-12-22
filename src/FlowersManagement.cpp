#include "FlowersManagement.h"
#include "Flowers.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QHeaderView>
#include <QMessageBox>

FlowersManagement::FlowersManagement(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(20, 20, 20, 20);

    QLabel *titleLabel = new QLabel("Gestion des fleurs");
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #333;");
    mainLayout->addWidget(titleLabel);

    // Flowers table
    flowersTable = new QTableWidget;
    flowersTable->setColumnCount(3);
    flowersTable->setHorizontalHeaderLabels({"ID", "Nom", "Prix (€)"});
    flowersTable->setStyleSheet(
        "QTableWidget { border: 1px solid #ccc; border-radius: 4px; background-color: white; }"
        "QHeaderView::section { background-color: #f0f0f0; padding: 8px; border: none; border-bottom: 1px solid #ccc; }"
        "QTableWidget::item { padding: 8px; border-bottom: 1px solid #eee; }"
        "QTableWidget::item:selected { background-color: #e3f2fd; color: #1976D2;}"
    );
    flowersTable->horizontalHeader()->setStretchLastSection(true);
    flowersTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    connect(flowersTable, &QTableWidget::itemSelectionChanged, this, &FlowersManagement::onFlowerSelected);
    mainLayout->addWidget(flowersTable);

    // Form for adding/editing flowers
    QHBoxLayout *formLayout = new QHBoxLayout;
    
    QLabel *nameLabel = new QLabel("Nom:");
    formLayout->addWidget(nameLabel);
    
    nameEdit = new QLineEdit;
    nameEdit->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    formLayout->addWidget(nameEdit);
    
    QLabel *priceLabel = new QLabel("Prix:");
    formLayout->addWidget(priceLabel);
    
    priceSpin = new QDoubleSpinBox;
    priceSpin->setRange(0.0, 100.0);
    priceSpin->setSingleStep(0.5);
    priceSpin->setStyleSheet("padding: 8px; border: 1px solid #ccc; border-radius: 4px;");
    formLayout->addWidget(priceSpin);
    
    addButton = new QPushButton("Ajouter");
    addButton->setStyleSheet(
        "QPushButton { background-color: #4CAF50; color: white; padding: 8px 16px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #45a049; }"
    );
    connect(addButton, &QPushButton::clicked, this, &FlowersManagement::addFlower);
    formLayout->addWidget(addButton);
    
    updateButton = new QPushButton("Modifier");
    updateButton->setStyleSheet(
        "QPushButton { background-color: #2196F3; color: white; padding: 8px 16px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #1976D2; }"
    );
    connect(updateButton, &QPushButton::clicked, this, &FlowersManagement::updateFlower);
    updateButton->setEnabled(false);
    formLayout->addWidget(updateButton);
    
    deleteButton = new QPushButton("Supprimer");
    deleteButton->setStyleSheet(
        "QPushButton { background-color: #f44336; color: white; padding: 8px 16px; border: none; border-radius: 4px; }"
        "QPushButton:hover { background-color: #d32f2f; }"
    );
    connect(deleteButton, &QPushButton::clicked, this, &FlowersManagement::deleteFlower);
    deleteButton->setEnabled(false);
    formLayout->addWidget(deleteButton);
    
    formLayout->addStretch();
    mainLayout->addLayout(formLayout);
    
    mainLayout->addStretch();
    setLayout(mainLayout);
    
    loadFlowers();
}

void FlowersManagement::loadFlowers() {
    flowersTable->setRowCount(0);
    QVector<Flower> flowers = Flowers::getFlowers();
    
    for (int i = 0; i < flowers.size(); ++i) {
        const Flower& flower = flowers[i];
        flowersTable->insertRow(i);
        
        flowersTable->setItem(i, 0, new QTableWidgetItem(QString::number(flower.id)));
        flowersTable->setItem(i, 1, new QTableWidgetItem(flower.name));
        flowersTable->setItem(i, 2, new QTableWidgetItem(QString::number(flower.price, 'f', 2)));
    }
}

void FlowersManagement::addFlower() {
    QString name = nameEdit->text().trimmed();
    double price = priceSpin->value();
    
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un nom pour la fleur");
        return;
    }
    
    if (Flowers::addFlower(name, price)) {
        QMessageBox::information(this, "Succès", "Fleur ajoutée avec succès");
        nameEdit->clear();
        priceSpin->setValue(0.0);
        loadFlowers();
        emit flowersChanged();
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de l'ajout de la fleur");
    }
}

void FlowersManagement::updateFlower() {
    QList<QTableWidgetItem*> selectedItems = flowersTable->selectedItems();
    if (selectedItems.isEmpty()) {
        return;
    }
    
    int row = selectedItems.first()->row();
    int id = flowersTable->item(row, 0)->text().toInt();
    QString name = nameEdit->text().trimmed();
    double price = priceSpin->value();
    
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez saisir un nom pour la fleur");
        return;
    }
    
    if (Flowers::updateFlower(id, name, price)) {
        QMessageBox::information(this, "Succès", "Fleur modifiée avec succès");
        loadFlowers();
        emit flowersChanged();
    } else {
        QMessageBox::warning(this, "Erreur", "Échec de la modification de la fleur");
    }
}

void FlowersManagement::deleteFlower() {
    QList<QTableWidgetItem*> selectedItems = flowersTable->selectedItems();
    if (selectedItems.isEmpty()) {
        return;
    }
    
    int row = selectedItems.first()->row();
    int id = flowersTable->item(row, 0)->text().toInt();
    QString name = flowersTable->item(row, 1)->text();
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Confirmation", 
        QString("Êtes-vous sûr de vouloir supprimer la fleur '%1' ?").arg(name),
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        if (Flowers::deleteFlower(id)) {
            QMessageBox::information(this, "Succès", "Fleur supprimée avec succès");
            nameEdit->clear();
            priceSpin->setValue(0.0);
            updateButton->setEnabled(false);
            deleteButton->setEnabled(false);
            loadFlowers();
            emit flowersChanged();
        } else {
            QMessageBox::warning(this, "Erreur", "Échec de la suppression de la fleur");
        }
    }
}

void FlowersManagement::onFlowerSelected() {
    QList<QTableWidgetItem*> selectedItems = flowersTable->selectedItems();
    if (selectedItems.isEmpty()) {
        nameEdit->clear();
        priceSpin->setValue(0.0);
        updateButton->setEnabled(false);
        deleteButton->setEnabled(false);
        return;
    }
    
    int row = selectedItems.first()->row();
    nameEdit->setText(flowersTable->item(row, 1)->text());
    priceSpin->setValue(flowersTable->item(row, 2)->text().toDouble());
    updateButton->setEnabled(true);
    deleteButton->setEnabled(true);
}