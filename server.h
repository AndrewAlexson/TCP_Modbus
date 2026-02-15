#ifndef SERVER_H
#define SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTextEdit>
#include <QTcpSocket>
#include <QLineEdit>
#include <QRegExpValidator>

class Server : public QTcpServer
{
    Q_OBJECT
private:
    int n_porta;
    QTextEdit *textEdit;
    QTcpSocket *socket;
    qintptr socket_descriptor;
    QLineEdit *lineEdit;
public:
    explicit Server(int port,QObject *parent = nullptr);
    void set_TextEdit(QTextEdit *textEdit_in,QLineEdit *lineEdit_in);

    // QTcpServer interface
protected:
    void incomingConnection(qintptr handle);
public slots:
    void slot_ReadyRead();
    void slot_Disconnected();
    void send_Message();
};

#endif // SERVER_H
