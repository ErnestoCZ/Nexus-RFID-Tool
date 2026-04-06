#pragma once

#include <QMainWindow>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QLabel>
#include <QTextEdit>
#include "common_defs.h"
#include "common_functions.h"
QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pb_scanDevices_clicked();

    void on_pb_openDevices_clicked();

    void on_pb_readCommand_clicked();

    void on_pb_writeCommand_clicked();
    void updateUI();
    void serialPortStatusHandler(QSerialPort::SerialPortError error);
    void onReadyRead();
    void onNewLogEntry(QString message);
signals:
    void updateUISignal();
    void newLogEntry(QString message);

private:
    Ui::MainWindow *ui;
    QSerialPort m_serialPort{};
    QLabel* m_statusLabel = new QLabel(this);
    QTextEdit* m_loggerTextEdit = nullptr;
};
