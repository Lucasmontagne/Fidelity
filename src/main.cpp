#include "Database.h"
#include <QApplication>
#include "MainWindow.h"
#include <QDebug>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    if (!Database::connect()) {
        qDebug() << "Database connection failed";
        return 1;
    }

    MainWindow window;
    window.show();

    return app.exec();
}