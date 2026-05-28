#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "kitap.h"
#include "odunc_alma.h"
#include "odunc_teslim.h"
#include "uye.h"
#include <QSqlError>
#include <QIcon>
#include <QSize>
#include <QDebug>


MainWindow::MainWindow(QSqlDatabase database, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->pbUye_islem->setText("");
    ui->pbKitap_islem->setText("");
    ui->pbOdunc_al->setText("");
    ui->pbTeslim_et->setText("");

    ui->pbUye_islem->setIcon(QIcon(":/images/user.jpg"));
    ui->pbUye_islem->setIconSize(QSize(80,80));

    ui->pbKitap_islem->setIcon(QIcon(":/images/book.jpg"));
    ui->pbKitap_islem->setIconSize(QSize(80,80));

    ui->pbOdunc_al->setIcon(QIcon(":/images/odunc_1.jpg"));
    ui->pbOdunc_al->setIconSize(QSize(80,80));

    ui->pbTeslim_et->setIcon(QIcon(":/images/odunc_2.jpg"));
    ui->pbTeslim_et->setIconSize(QSize(80,80));

    ui->pbUye_islem->setFixedSize(110,110);
    ui->pbKitap_islem->setFixedSize(110,110);
    ui->pbOdunc_al->setFixedSize(110,110);
    ui->pbTeslim_et->setFixedSize(110,110);

    this->database = database;

    if(!this->database.open())
    {
        ui->statusbar->showMessage("veri tabanına bağlanmadı.");
        QMessageBox::critical(this, "Hata", this->database.lastError().text());
    }
    else
    {
        ui->statusbar->showMessage("veri tabanına bağlandı.");
        qDebug() << "DB yolu:" << this->database.databaseName();
        database.setDatabaseName("/Users/kubraalkayis/Desktop/Qt_projeler/Kutuphane.db");
    }

    sorgu = new QSqlQuery(this->database);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pbUye_islem_clicked()
{
    Uye * uyeler= new Uye(database,this);
    uyeler->show();
}

void MainWindow::on_pbKitap_islem_clicked()
{
    kitap *kitaplar=new kitap(database,this);
    kitaplar->show();
}

void MainWindow::on_pbOdunc_al_clicked()
{
    odunc_alma * odunc_alinanlar = new odunc_alma(database,this);
    odunc_alinanlar->show();
}

void MainWindow::on_pbTeslim_et_clicked()
{

    odunc_teslim *teslim_edilenler = new odunc_teslim(database, this);
    teslim_edilenler->show();

}




