#include "server.h"

Server::Server(int port, QObject *parent):QTcpServer(parent),n_porta(port)
{
    socket = nullptr;
}

void Server::set_TextEdit(QTextEdit *textEdit_in,QLineEdit *lineEdit_in)
{
    textEdit = textEdit_in;
    lineEdit = lineEdit_in;
    if(!listen(QHostAddress::Any,n_porta)) textEdit->append("Error!!! Server is not started");
    else textEdit->append("Server is started on port № "+QString::number(n_porta));
}

void Server::incomingConnection(qintptr handle)
{
    socket_descriptor = handle;
    textEdit->append("Client № "+QString::number(handle)+ " connected!!!");
    socket = new QTcpSocket(this);
    socket->setSocketDescriptor(handle);
    connect(socket,SIGNAL(readyRead()),this,SLOT(slot_ReadyRead()));
    connect(socket,SIGNAL(disconnected()),this,SLOT(slot_Disconnected()));
}

void Server::slot_ReadyRead()
{
    QByteArray readData = socket->readAll();
    textEdit->append("0x" + readData.toHex());
}

void Server::slot_Disconnected()
{
    textEdit->append("Client № "+QString::number(socket_descriptor)+ " disconnected!!!");
}

void Server::send_Message()
{
    QString sMsg = lineEdit->text();
    if(sMsg[0] != '0' || sMsg[1] != 'x')
    {
        textEdit->append("Message must begin with 0x");
        return;
    }

    sMsg.remove(0,2);
    if(sMsg.length() == 0)
    {
        textEdit->append("No data for send");
        return;
    }

    if((sMsg.length() % 2) != 0)
    {
        textEdit->append("Not a whole lot of byte");
        return;
    }
    if(socket == nullptr) textEdit->append("The is not incoming client");
    else
    {
        QByteArray sendMsg = QByteArray::fromHex(sMsg.toLocal8Bit());
        if(socket->write(sendMsg) != -1) textEdit->append("SEND: 0x"+QString(sendMsg.toHex())+" length: "+QString::number(sendMsg.length()));
        else textEdit->append("Send error");
    }
}
