#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Widget)
{
    ui->setupUi(this);
    QRegExp exp("0x[A-Fa-f0-9]+");
    QValidator *validator = new QRegExpValidator(exp,this);
    ui->lineEdit_2->setValidator(validator);

    server = nullptr;
}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_pushButton_clicked()
{
    if(server == nullptr)
    {
    server = new  Server(ui->lineEdit->text().toInt(),this);
    server->set_TextEdit(ui->textEdit,ui->lineEdit_2);
    }
}

void Widget::on_pushButton_2_clicked()
{
    if(server != nullptr)server->send_Message();
    else ui->textEdit->append("Server not started");
}
