#include "odunc_alma.h"
#include "ui_odunc_alma.h"
#include <QSqlError>

odunc_alma::odunc_alma(QSqlDatabase database, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::odunc_alma)
{
    ui->setupUi(this);
    db = database;
    sorgu = new QSqlQuery(db);

    listele();
}

odunc_alma::~odunc_alma()
{
    delete ui;
}

void odunc_alma::listele()
{
    QSqlQuery sorguUye(db);
    sorguUye.prepare("select * from Uye");

    if(!sorguUye.exec())
    {
        QMessageBox::critical(this,"Hata",sorguUye.lastError().text());
        return;
    }

    modelUye = new QSqlQueryModel();
    modelUye->setQuery(sorguUye);
    ui->tv_uyeler->setModel(modelUye);


    QSqlQuery *sorguKitap = new QSqlQuery(db);
    sorguKitap->prepare("select * from Kitap");
    if(!sorguKitap->exec())
    {
        QMessageBox::critical(this,"Hata","Kitap tablosuna erişilirken sorun oluştu.");
        return;
    }

    modelKitap = new QSqlQueryModel();
    modelKitap->setQuery(*sorguKitap);

    ui->tv_kitaplar->setModel(modelKitap);


    QSqlQuery *sorguOdunc = new QSqlQuery(db);

    sorguOdunc->prepare("select * from OduncAlinan");

    if(!sorguOdunc->exec())
    {
        QMessageBox::critical(this,"Hata","Ödünç alınan kitaplar listelenirken sorun oluştu.");
        return;
    }

    modelOdunc = new QSqlQueryModel();
    modelOdunc->setQuery(*sorguOdunc);

    ui->tv_odunc_alinanlar->setModel(modelOdunc);
}

void odunc_alma::on_tv_uyeler_clicked(const QModelIndex &index)
{
    ui->le_uye_no->setText(modelUye->index(index.row(),0).data().toString()
        );
}

void odunc_alma::on_tv_kitaplar_clicked(const QModelIndex &index)
{
    ui->le_kitap_no->setText(modelKitap->index(index.row(),0).data().toString()
        );
}

void odunc_alma::on_pb_odunc_al_clicked()
{
    if(ui->le_uye_no->text().isEmpty() ||
        ui->le_kitap_no->text().isEmpty() ||
        ui->de_odunc_alma->text().isEmpty())
    {
        QMessageBox::critical(this,"Hata","Gerekli alanları doldurunuz!");
        return;
    }

    QSqlQuery *kontrol = new QSqlQuery(db);

    kontrol->prepare("select * from OduncAlinan where UyeNo=? and KitapNo=?");

    kontrol->addBindValue(ui->le_uye_no->text());
    kontrol->addBindValue(ui->le_kitap_no->text());

    if(!kontrol->exec())
    {
        QMessageBox::critical(this,"Hata","Kontrol işlemi sırasında hata oluştu.");
        return;
    }

    if(kontrol->next())
    {
        QMessageBox::critical(this,"Hata","Bu üye bu kitabı zaten ödünç almış.");
        return;
    }


    QSqlQuery *stokSorgu = new QSqlQuery(db);

    stokSorgu->prepare("select KitapSayisi from Kitap where KitapNo=?");

    stokSorgu->addBindValue(ui->le_kitap_no->text());

    if(!stokSorgu->exec())
    {
        QMessageBox::critical(this,"Hata","Stok kontrolü yapılamadı.");
        return;
    }

    int stok = 0;

    if(stokSorgu->next())
    {
        stok = stokSorgu->value(0).toInt();
    }


    QSqlQuery *alinanSorgu = new QSqlQuery(db);

    alinanSorgu->prepare("select * from OduncAlinan where KitapNo=?");

    alinanSorgu->addBindValue(ui->le_kitap_no->text());

    if(!alinanSorgu->exec())
    {
        QMessageBox::critical(this, "Hata","Ödünç kontrolü yapılamadı.");
        return;
    }

    int alinanSayisi = 0;

    while(alinanSorgu->next())
    {
        alinanSayisi++;
    }

    if(alinanSayisi >= stok)
    {
        QMessageBox::critical(this,"Hata","Bu kitap stokta yok.");
        return;
    }


    QSqlQuery ekleSorgu(db);

    ekleSorgu.prepare("insert into OduncAlinan(UyeNo, KitapNo, OduncAlinanTarih) values(?,?,?)");

    ekleSorgu.addBindValue(ui->le_uye_no->text());
    ekleSorgu.addBindValue(ui->le_kitap_no->text());
    ekleSorgu.addBindValue(ui->de_odunc_alma->date().toString("dd.MM.yyyy"));

    if(!ekleSorgu.exec())
    {
        QMessageBox::critical(this, "Hata", ekleSorgu.lastError().text());
        return;
    }

    listele();
}
