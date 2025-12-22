#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>

class UserDetails;
class AddPurchase;
class UserRegistration;
class ProductRegistration;
class EditData;
class FlowersManagement;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void onPurchaseAdded(int userId);
    void onUserAdded();
    void onProductAdded();
    void onUserDeleted();
    void onProductDeleted();
    void onPurchaseDeleted(int userId);
    void onTabChanged(int index);

private:
    QTabWidget *tabWidget;
    UserDetails *userDetailsTab;
    AddPurchase *addPurchaseTab;
    UserRegistration *userRegistrationTab;
    ProductRegistration *productRegistrationTab;
    EditData *editDataTab;
    FlowersManagement *flowersManagementTab;
};

#endif