#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>//şuan için kullanmıyoruz
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMessageBox>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QSqlDatabase, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pbUye_islem_clicked();

    void on_pbKitap_islem_clicked();

    void on_pbOdunc_al_clicked();

    void on_pbTeslim_et_clicked();

private:
    Ui::MainWindow *ui;
    QSqlDatabase database;
    QSqlQueryModel *model,*model2;
    QSqlQuery *sorgu;
};
#endif // MAINWINDOW_H
