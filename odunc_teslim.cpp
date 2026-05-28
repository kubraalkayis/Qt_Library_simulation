#include "odunc_teslim.h"
#include "ui_odunc_teslim.h"
#include <QSqlError>

odunc_teslim::odunc_teslim(QSqlDatabase database, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::odunc_teslim)
{
    ui->setupUi(this);

    db = database;
    sorgu = new QSqlQuery(db);

    ui->le_uye_no->setEnabled(false);
    ui->le_kitap_no->setEnabled(false);

    listele();
}

odunc_teslim::~odunc_teslim()
{
    delete ui;
}

void odunc_teslim::listele()
{
    sorgu->prepare("select * from OduncAlinan");

    if(!sorgu->exec())
    {
        QMessageBox::critical(this, "Hata", "Ödünç alınan kitaplar listelenirken sorun oluştu.");
        return;
    }

    modelOduncAlinan = new QSqlQueryModel();
    modelOduncAlinan->setQuery(*sorgu);
    ui->tv_odunc_alinan->setModel(modelOduncAlinan);


    QSqlQuery *sorguTeslim = new QSqlQuery(db);
    sorguTeslim->prepare("select * from OduncTeslimEdilen");

    if(!sorguTeslim->exec())
    {
        QMessageBox::critical(this, "Hata", "Teslim edilen kitaplar listelenirken sorun oluştu.");
        return;
    }

    modelTeslimEdilen = new QSqlQueryModel();
    modelTeslimEdilen->setQuery(*sorguTeslim);
    ui->tv_odunc_teslim->setModel(modelTeslimEdilen);
}

void odunc_teslim::on_tv_odunc_alinan_clicked(const QModelIndex &index)
{
    ui->le_uye_no->setText(
        modelOduncAlinan->index(index.row(), 0).data().toString()
        );

    ui->le_kitap_no->setText(
        modelOduncAlinan->index(index.row(), 1).data().toString()
        );

    secilenAlmaTarihi =
        modelOduncAlinan->index(index.row(), 2).data().toString();
}


void odunc_teslim::on_pb_odunc_ver_clicked()
{
    if(ui->le_uye_no->text().isEmpty() ||
        ui->le_kitap_no->text().isEmpty())
    {
        QMessageBox::critical(this, "Hata", "Teslim etmek için bir kayıt seçiniz!");
        return;
    }

    QDate almaTarihi = QDate::fromString(secilenAlmaTarihi, "dd.MM.yyyy");
    QDate vermeTarihi = ui->de_odunc_verme->date();

    int gunFarki = almaTarihi.daysTo(vermeTarihi);
    int borc = 0;

    if(gunFarki > 15)
    {
        borc = (gunFarki - 15) * 4;
    }

    sorgu->prepare("insert into OduncTeslimEdilen(UyeNo, KitapNo, OduncAlinanTarih, OduncTeslimEdilenTarih, Borc) values(?,?,?,?,?)");

    sorgu->addBindValue(ui->le_uye_no->text());
    sorgu->addBindValue(ui->le_kitap_no->text());
    sorgu->addBindValue(secilenAlmaTarihi);
    sorgu->addBindValue(vermeTarihi.toString("dd.MM.yyyy"));
    sorgu->addBindValue(borc);

    if(!sorgu->exec())
    {
        QMessageBox::critical(this, "Hata", "Teslim edilen kitap kaydedilirken sorun oluştu.");
        return;
    }

    sorgu->prepare("delete from OduncAlinan where UyeNo=? and KitapNo=?");

    sorgu->addBindValue(ui->le_uye_no->text());
    sorgu->addBindValue(ui->le_kitap_no->text());

    if(!sorgu->exec())
    {
        QMessageBox::critical(this, "Hata", "Ödünç alınan kayıt silinirken sorun oluştu.");
        return;
    }

    QMessageBox::information(this, "Bilgi", "Ödünç teslim işlemi başarıyla yapıldı.");

    ui->le_uye_no->clear();
    ui->le_kitap_no->clear();
    secilenAlmaTarihi.clear();

    listele();
}

