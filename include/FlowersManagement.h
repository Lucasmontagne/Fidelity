#ifndef FLOWERSMANAGEMENT_H
#define FLOWERSMANAGEMENT_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QDoubleSpinBox>

class FlowersManagement : public QWidget {
    Q_OBJECT

public:
    FlowersManagement(QWidget *parent = nullptr);

signals:
    void flowersChanged();

public slots:
    void loadFlowers();
    void addFlower();
    void updateFlower();
    void deleteFlower();
    void onFlowerSelected();

private:
    QTableWidget *flowersTable;
    QLineEdit *nameEdit;
    QDoubleSpinBox *priceSpin;
    QPushButton *addButton;
    QPushButton *updateButton;
    QPushButton *deleteButton;
};

#endif // FLOWERSMANAGEMENT_H