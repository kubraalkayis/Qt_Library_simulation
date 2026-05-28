#ifndef ODUNC_TESLIM_H
#define ODUNC_TESLIM_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMessageBox>
#include <QDate>

namespace Ui {
class odunc_teslim;
}

class odunc_teslim : public QMainWindow
{
    Q_OBJECT

public:
    explicit odunc_teslim(QSqlDatabase database, QWidget *parent = nullptr);
    ~odunc_teslim();

    void listele();

private slots:
    void on_tv_odunc_alinan_clicked(const QModelIndex &index);


    void on_pb_odunc_ver_clicked();

private:
    Ui::odunc_teslim *ui;

    QSqlDatabase db;
    QSqlQuery *sorgu;

    QSqlQueryModel *modelOduncAlinan;
    QSqlQueryModel *modelTeslimEdilen;

    QString secilenAlmaTarihi;
};

#endif
