#ifndef UYE_H
#define UYE_H

#include <QMainWindow>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QMessageBox>

namespace Ui {
class Uye;
}

class Uye : public QMainWindow
{
    Q_OBJECT

public:
    explicit Uye(QSqlDatabase, QWidget *parent = nullptr);
    ~Uye();
    void listele();

private slots:
    void on_tv_uye_clicked(const QModelIndex &index);

    void on_pb_yeni_kayit_clicked();

    void on_pb_guncelle_clicked();

    void on_pb_sil_clicked();

private:
    Ui::Uye *ui;
    QSqlQuery *sorgu;
    QSqlQueryModel *model,*model2;
    QSqlDatabase db;

};

#endif // UYE_H
