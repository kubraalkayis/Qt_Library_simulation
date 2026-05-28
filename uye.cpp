#include "uye.h"
#include "ui_uye.h"
#include <QSqlError>

Uye::Uye(QSqlDatabase database, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Uye)
{
    ui->setupUi(this);

    db = database;
    sorgu = new QSqlQuery(db);
    ui->le_uye_no->setEnabled(false);

    listele();
}
Uye::~Uye()
{
    delete ui;
}

void Uye::listele()
{
    sorgu->prepare("select * from Uye");
    if(!sorgu->exec())
    {

        QMessageBox::critical(this, "Hata", sorgu->lastError().text());
        return;

    }
    model = new QSqlQueryModel();
    model->setQuery(*sorgu);
    ui->tv_uye->setModel(model);

}

void Uye::on_tv_uye_clicked(const QModelIndex &index)
{
    ui->le_uye_no->setText(model->index(index.row(),0).data().toString());
    ui->le_uye_ad->setText(model->index(index.row(),1).data().toString());
    ui->le_uye_soyad->setText(model->index(index.row(),2).data().toString());
}


void Uye::on_pb_yeni_kayit_clicked()
{
    if(ui->le_uye_ad->text().isEmpty() ||ui->le_uye_soyad->text().isEmpty())

    {
        QMessageBox::critical(this,"hata","Gerekli alanları doldurunuz!");
        return;
    }

    sorgu->prepare("insert into Uye(UyeAd,UyeSoyad) values(?,?)");
    sorgu->addBindValue(ui->le_uye_ad->text());
    sorgu->addBindValue(ui->le_uye_soyad->text());
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","Yeni kayıt eklenirken sorun oluştu.");
    }
    listele();

}


void Uye::on_pb_guncelle_clicked()
{
    sorgu->prepare("update Uye set UyeAd=?, UyeSoyad=? where UyeNo=?");
    sorgu->addBindValue(ui->le_uye_ad->text());
    sorgu->addBindValue(ui->le_uye_soyad->text());
    sorgu->addBindValue(ui->le_uye_no->text());
    if(!sorgu->exec())
    {
        QMessageBox::critical(this,"hata","yeni kayıt eklenirken sorun oluştu.");
    }
    listele();
}


void Uye::on_pb_sil_clicked()
{
    sorgu->prepare("select * from OduncAlinan where UyeNo=?");
    sorgu->addBindValue(ui->le_uye_no->text());
    sorgu->exec();
    int sayac=0;
    while(sorgu->next())
    {
        sayac++;
    }
    if(sayac>0)
    {
        QMessageBox::critical(this,"hata","Üye silinemez, ödünç almış olduğu kitap var var.");

    }
    else
    {
        sorgu->prepare("Delete from Uye where UyeNo=?");
        sorgu->addBindValue(ui->le_uye_no->text());
        if(!sorgu->exec())
        {
            QMessageBox::critical(this,"hata","Silme yapılırken sorun oluştu.");
        }
        listele();
    }
}

