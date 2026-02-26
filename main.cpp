#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName("MojeFirma");
    QCoreApplication::setApplicationName("TodoDesktop");
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
