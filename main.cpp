#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QSqlDatabase database = QSqlDatabase::addDatabase("QSQLITE");
    database.setDatabaseName("/Users/kubraalkayis/Desktop/Qt_projeler/Kutuphane.db");

    MainWindow w(database);
    w.show();

    return a.exec();
}
