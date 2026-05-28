#include "kitap.h"
#include "ui_kitap.h"
#include <QSqlError>

kitap::kitap(QSqlDatabase database, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::kitap)
{
    ui->setupUi(this);

    db = database;
    sorgu = new QSqlQuery(db);
    ui->le_kitap_no->setEnabled(false);

    listele();
}

kitap::~kitap()
{
    delete ui;
}

void kitap::listele()
{
    sorgu->prepare("select * from Kitap");

    if(!sorgu->exec())
    {
        QMessageBox::critical(this, "Hata", "Kitap tablosuna erişilirken sorun oluştu.");
        return;
    }

    model = new QSqlQueryModel();
    model->setQuery(*sorgu);
    ui->tv_kitap->setModel(model);
}

void kitap::on_tv_kitap_clicked(const QModelIndex &index)
{
    QString kitapNo = model->index(index.row(), 0).data().toString();

    ui->le_kitap_no->setText(kitapNo);
    ui->le_kitap_ad->setText(model->index(index.row(), 1).data().toString());
    ui->le_kitap_say->setText(model->index(index.row(), 2).data().toString());

    QSqlQuery *sorguOdunc = new QSqlQuery(db);
    sorguOdunc->prepare("select * from OduncAlinan where KitapNo=?");
    sorguOdunc->addBindValue(kitapNo);

    if(!sorguOdunc->exec())
    {
        QMessageBox::critical(this, "Hata", "Ödünç alınan kitap bilgileri getirilirken sorun oluştu.");
        return;
    }

    modelOdunc = new QSqlQueryModel();
    modelOdunc->setQuery(*sorguOdunc);
    ui->tv_odunc_durumu->setModel(modelOdunc);

    QSqlQuery *sorguGecmis = new QSqlQuery(db);
    sorguGecmis->prepare("select * from OduncTeslimEdilen where KitapNo=?");
    sorguGecmis->addBindValue(kitapNo);

    if(!sorguGecmis->exec())
    {
        QMessageBox::critical(this, "Hata", "Teslim edilmiş kitap bilgileri getirilirken sorun oluştu.");
        return;
    }

    modelGecmis = new QSqlQueryModel();
    modelGecmis->setQuery(*sorguGecmis);
    ui->tv_onceki_odunc_durumlari->setModel(modelGecmis);
}

void kitap::on_pb_yeni_kayit_clicked()
{
    if(ui->le_kitap_ad->text().isEmpty() ||
        ui->le_kitap_say->text().isEmpty())
    {
        QMessageBox::critical(this, "Hata", "Gerekli alanları doldurunuz!");
        return;
    }

    sorgu->prepare("insert into Kitap(KitapAd, KitapSayisi) values(?,?)");
    sorgu->addBindValue(ui->le_kitap_ad->text());
    sorgu->addBindValue(ui->le_kitap_say->text());

    if(!sorgu->exec())
    {
        QMessageBox::critical(this, "Hata", "Yeni kayıt eklenirken sorun oluştu.");
        return;
    }

    listele();
}

void kitap::on_pb_guncelle_clicked()
{
    if(ui->le_kitap_no->text().isEmpty() ||
        ui->le_kitap_ad->text().isEmpty() ||
        ui->le_kitap_say->text().isEmpty())
    {
        QMessageBox::critical(this, "Hata", "Gerekli alanları doldurunuz!");
        return;
    }

    sorgu->prepare("update Kitap set KitapAd=?, KitapSayisi=? where KitapNo=?");
    sorgu->addBindValue(ui->le_kitap_ad->text());
    sorgu->addBindValue(ui->le_kitap_say->text());
    sorgu->addBindValue(ui->le_kitap_no->text());

    if(!sorgu->exec())
    {
        QMessageBox::critical(this, "Hata", "Kitap güncellenirken sorun oluştu.");
        return;
    }

    listele();
}

void kitap::on_pb_sil_clicked()
{
    if(ui->le_kitap_no->text().isEmpty())
    {
        QMessageBox::critical(this, "Hata", "Silmek için bir kitap seçiniz!");
        return;
    }

    sorgu->prepare("select * from OduncAlinan where KitapNo=?");
    sorgu->addBindValue(ui->le_kitap_no->text());

    if(!sorgu->exec())
    {
        QMessageBox::critical(this, "Hata", "Ödünç kontrolü yapılırken sorun oluştu.");
        return;
    }

    if(sorgu->next())
    {
        QMessageBox::critical(this, "Hata", "Kitap silinemez, bu kitap bir üyeye ödünç verilmiştir.");
        return;
    }

    sorgu->prepare("delete from Kitap where KitapNo=?");
    sorgu->addBindValue(ui->le_kitap_no->text());

    if(!sorgu->exec())
    {
        QMessageBox::critical(this, "Hata", "Silme yapılırken sorun oluştu.");
        return;
    }

    listele();
}
