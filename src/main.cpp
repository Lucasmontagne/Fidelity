#include "Database.h"
#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    if (!Database::connect()) {
        return 1;
    }

    MainWindow window;
    window.show();

    return app.exec();
}