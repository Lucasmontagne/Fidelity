#include "MainWindow.h"
#include "UserRegistration.h"
#include "ProductRegistration.h"
#include "AddPurchase.h"
#include "UserDetails.h"
#include "EditData.h"
#include "FlowersManagement.h"
#include <QApplication>
#include <QScreen>
#include <QIcon>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    tabWidget = new QTabWidget;
    // Create tabs
    userRegistrationTab = new UserRegistration;
    productRegistrationTab = new ProductRegistration;
    addPurchaseTab = new AddPurchase;
    userDetailsTab = new UserDetails;
    flowersManagementTab = new FlowersManagement;
    editDataTab = new EditData;
    // Add tabs to tab widget
    tabWidget->addTab(addPurchaseTab, "Associer un achat");
    tabWidget->addTab(userDetailsTab, "Résumé des achats");
    tabWidget->addTab(userRegistrationTab, "Nouveau client");
    tabWidget->addTab(productRegistrationTab, "Nouvel article");
    tabWidget->addTab(flowersManagementTab, "Gestion des fleurs");
    tabWidget->addTab(editDataTab, "Modifier des données");
    setCentralWidget(tabWidget);
    // Connect signals and slots
    connect(addPurchaseTab, &AddPurchase::purchaseAdded, this, &MainWindow::onPurchaseAdded);
    connect(userRegistrationTab, &UserRegistration::userAdded, this, &MainWindow::onUserAdded);
    connect(productRegistrationTab, &ProductRegistration::productAdded, this, &MainWindow::onProductAdded);
    connect(flowersManagementTab, &FlowersManagement::flowersChanged, addPurchaseTab, &AddPurchase::loadFlowers);
    connect(editDataTab, &EditData::userDeleted, this, &MainWindow::onUserDeleted);
    connect(editDataTab, &EditData::productDeleted, this, &MainWindow::onProductDeleted);
    connect(editDataTab, &EditData::purchaseDeleted, this, &MainWindow::onPurchaseDeleted);
    connect(tabWidget, &QTabWidget::currentChanged, this, &MainWindow::onTabChanged);
    // Set window properties
    setWindowTitle("Fidelity");
    setWindowIcon(QIcon(":/Logo4.png"));
    setMinimumSize(1000, 600);
    resize(900, 700);

    // Center the window
    QRect screenGeometry = QApplication::primaryScreen()->geometry();
    int x = (screenGeometry.width() - width()) / 2;
    int y = (screenGeometry.height() - height()) / 2;
    move(x, y);

    // Apply styling
    setStyleSheet(
        "QMainWindow { background-color: #f5f5f5; }"
        "QTabWidget::pane { border: 1px solid #cccccc; background-color: white; }"
        "QTabBar::tab { background-color: #e0e0e0; padding: 10px 20px; margin-right: 2px; border-radius: 5px 5px 0 0; }"
        "QTabBar::tab:selected { background-color: white; font-weight: bold; }"
        "QTabBar::tab:hover { background-color: #f0f0f0; }"
    );
    addPurchaseTab->resetCombos();
}

void MainWindow::onPurchaseAdded(int userId) {
    tabWidget->setCurrentIndex(1); // Index of "Résumé des achats" tab
    userDetailsTab->selectUser(userId);
    userDetailsTab->refreshCurrentPurchases(); // Refresh purchases for the selected user
    editDataTab->loadPurchases(); // Refresh purchase table in edit data
}

void MainWindow::onUserAdded() {
    addPurchaseTab->loadUsers();
    userDetailsTab->loadUsers();
    editDataTab->loadUsers();
}

void MainWindow::onProductAdded() {
    addPurchaseTab->loadProducts();
    editDataTab->loadProducts();
}

void MainWindow::onUserDeleted() {
    addPurchaseTab->loadUsers();
    userDetailsTab->loadUsers();
    editDataTab->loadUsers();
}

void MainWindow::onProductDeleted() {
    addPurchaseTab->loadProducts();
    editDataTab->loadProducts();
}

void MainWindow::onPurchaseDeleted(int userId) {
    editDataTab->loadPurchases();
    // Refresh UserDetails if the deleted purchase was for the currently selected user
    int selectedUserId = userDetailsTab->getSelectedUserId();
    if (selectedUserId != -1 && selectedUserId == userId) {
        userDetailsTab->refreshCurrentPurchases();
    }
}

void MainWindow::onTabChanged(int index) {
    if (index == 0) { // Index of "Associer un achat" tab
        addPurchaseTab->resetCombos();
    }
}