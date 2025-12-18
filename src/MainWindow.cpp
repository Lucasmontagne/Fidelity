#include "MainWindow.h"
#include "UserRegistration.h"
#include "ProductRegistration.h"
#include "AddPurchase.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    tabWidget = new QTabWidget;
    tabWidget->addTab(new UserRegistration, "Register User");
    tabWidget->addTab(new ProductRegistration, "Register Product");
    tabWidget->addTab(new AddPurchase, "Add Purchase");
    setCentralWidget(tabWidget);
    setWindowTitle("Fidelity App");
}