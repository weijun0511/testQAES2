#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_pushButtonEncode_clicked()
{
    QByteArray key = ui->textEdit_Key->toPlainText().toLatin1();
    QByteArray iv = ui->textEdit_Iv->toPlainText().toLatin1();
    QByteArray data = ui->textEdit_Data->toPlainText().toUtf8();

    QAESEncryption enc(key, iv);

    QByteArray input = data;
    QString result = enc.encrypt(input);

    ui->textEdit_Result->setText(result);

    qDebug() << key;
    qDebug() << iv;
    qDebug() << data;
    qDebug() << input;
    qDebug() << result;
}


void Widget::on_pushButtonDecode_clicked()
{
    QByteArray key = ui->textEdit_Key->toPlainText().toLatin1();
    QByteArray iv = ui->textEdit_Iv->toPlainText().toLatin1();
    QByteArray data = ui->textEdit_Data->toPlainText().toUtf8();

    QAESEncryption dec(key, iv);

    QByteArray input = data;
    QString result = dec.decrypt(input);

    ui->textEdit_Result->setText(result);

    qDebug() << key;
    qDebug() << iv;
    qDebug() << data;
    qDebug() << input;
    qDebug() << result;
}

