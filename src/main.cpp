#include <QApplication>
#include "main_window.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    XivInputStandalone::MainWindow window {};
    return app.exec();        // Start the event loop
}