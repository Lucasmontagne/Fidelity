#include "MainWindow.h"
#include "UserRegistration.h"
#include "ProductRegistration.h"
#include "AddPurchase.h"
#include "UserDetails.h"
#include "EditData.h"
#include <QApplication>
#include <QScreen>
#include <QIcon>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    tabWidget = new QTabWidget;
    tabWidget->addTab(new UserRegistration, "Nouveau Client");
    tabWidget->addTab(new ProductRegistration, "Nouvel article");
    tabWidget->addTab(new AddPurchase, "Associer Achat");
    tabWidget->addTab(new UserDetails, "Résumé Achats");
    tabWidget->addTab(new EditData, "Modifier Données");
    setCentralWidget(tabWidget);
    setWindowTitle("Fidelity");
    setWindowIcon(QIcon(":/Logo4.png"));
    setMinimumSize(800, 600);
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
}