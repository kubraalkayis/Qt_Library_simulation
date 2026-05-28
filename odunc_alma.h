#ifndef ODUNC_ALMA_H
#define ODUNC_ALMA_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMessageBox>

namespace Ui {
class odunc_alma;
}

class odunc_alma : public QMainWindow
{
    Q_OBJECT

public:
    explicit odunc_alma(QSqlDatabase database, QWidget *parent = nullptr);
    ~odunc_alma();

    void listele();

private slots:
    void on_tv_uyeler_clicked(const QModelIndex &index);

    void on_tv_kitaplar_clicked(const QModelIndex &index);

    void on_pb_odunc_al_clicked();

private:
    Ui::odunc_alma *ui;

    QSqlDatabase db;

    QSqlQuery *sorgu;

    QSqlQueryModel *modelUye;
    QSqlQueryModel *modelKitap;
    QSqlQueryModel *modelOdunc;
};

#endif // ODUNC_ALMA_H
