#include "MainWindow.h"
#include "UserRegistration.h"
#include "ProductRegistration.h"
#include "AddPurchase.h"
#include "UserDetails.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    tabWidget = new QTabWidget;
    tabWidget->addTab(new UserRegistration, "Register User");
    tabWidget->addTab(new ProductRegistration, "Register Product");
    tabWidget->addTab(new AddPurchase, "Add Purchase");
    tabWidget->addTab(new UserDetails, "User Details");
    setCentralWidget(tabWidget);
    setWindowTitle("Fidelity App");
}