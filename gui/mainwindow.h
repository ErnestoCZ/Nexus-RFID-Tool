#pragma once

#include <QMainWindow>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QLabel>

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

// REVIEW(21): Es gibt noch keinen Empfang. Ein Slot für QSerialPort::readyRead fehlt: Bytes in einen QByteArray-Puffer sammeln und erst auswerten, wenn ein ganzer Rahmen da ist (Daten kommen stückweise an).
private slots:
    void on_pb_scanDevices_clicked();

    void on_pb_openDevices_clicked();

    void on_pb_readCommand_clicked();

    void on_pb_writeCommand_clicked();
    void updateUI();
    void serialPortStatusHandler(QSerialPort::SerialPortError error);
// REVIEW(22) [Vereinfachen]: Ein eigenes Signal, nur um den eigenen Slot aufzurufen, ist ein Umweg. updateUI() direkt aufrufen.
signals:
    void updateUISignal();

private:
    Ui::MainWindow *ui;
    QSerialPort m_serialPort{};
    // REVIEW(23): `new` als Standardwert im Header ist ungewöhnlich und leicht zu übersehen. Im Konstruktor anlegen. Die Klasse sollte nicht kopierbar sein (Q_DISABLE_COPY, kommt mit QObject schon mit).
    QLabel *statusLabel = new QLabel(this);
};
