#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Установка стиля
    app.setStyle("Fusion");
    MainWindow mainWindow;
    mainWindow.show();
    int result = app.exec();
    return result;
}
