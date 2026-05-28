#ifndef KITAP_H
#define KITAP_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMessageBox>

namespace Ui {
class kitap;
}

class kitap : public QMainWindow
{
    Q_OBJECT

public:
    explicit kitap(QSqlDatabase, QWidget *parent = nullptr);
    ~kitap();
    void listele();

private slots:
    void on_tv_kitap_clicked(const QModelIndex &index);

    void on_pb_yeni_kayit_clicked();

    void on_pb_guncelle_clicked();

    void on_pb_sil_clicked();

private:
    Ui::kitap *ui;
    QSqlQuery *sorgu,*sorguOdunc;
    QSqlQueryModel *model,*model2, *modelOdunc,*modelGecmis;
    QSqlDatabase db;

};

#endif // KITAP_H
