#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>

class UserDetails;
class AddPurchase;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void onPurchaseAdded(int userId);

private:
    QTabWidget *tabWidget;
    UserDetails *userDetailsTab;
    AddPurchase *addPurchaseTab;
};

#endif