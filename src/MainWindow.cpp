#include "MainWindow.h"
#include "UserRegistration.h"
#include "ProductRegistration.h"
#include "AddPurchase.h"
#include "UserDetails.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    tabWidget = new QTabWidget;
    tabWidget->addTab(new UserRegistration, "Nouveau Client");
    tabWidget->addTab(new ProductRegistration, "Nouvel article");
    tabWidget->addTab(new AddPurchase, "Associer Achat");
    tabWidget->addTab(new UserDetails, "Résumé Achats");
    setCentralWidget(tabWidget);
    setWindowTitle("Fidelity");
}