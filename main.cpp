#include "mainwindow.h"
#include "background.h"
#include <QApplication>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QIcon icon(":/app/icon/icon/329_kxU_icon.ico");
    a.setWindowIcon(icon);
    MainWindow w;
    w.show();
    return a.exec();
}



