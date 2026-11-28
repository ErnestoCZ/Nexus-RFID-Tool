#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTableWidget>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QString>
#include <QStatusBar>
#include <QDebug>
#include <QMessageBox>
#include "common_defs.h"


// REVIEW(24): Konstanten werden unten nicht genutzt (dort stehen 16 und 4). Entweder nutzen oder entfernen, und am besten aus common_defs.h nehmen, damit Firmware und GUI gleich zählen.
constexpr int BLOCKS_COUNT = 4;
constexpr int SECTOR_COUNT = 16;
Q_DECLARE_METATYPE(QSerialPortInfo)


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //SET Placeholder
    ui->cb_blockSelector->setPlaceholderText("Block number");
    ui->cb_sectorSelector->setPlaceholderText("Sector number");
    ui->lineEdit_Key->setInputMask("HH:HH:HH:HH:HH:HH;_");
    ui->lineEdit_Key->setPlaceholderText("Enter here the Key (default is FF:FF:FF:FF:FF:FF)");

    //SET UI OPTIONS
    for (int var = 0; var < 16; ++var) {
        ui->cb_sectorSelector->addItem(QString::number(var),var);
    }
    for (int var = 0; var < 4; ++var) {
        ui->cb_blockSelector->addItem(QString::number(var),var);
    }
    // REVIEW(26) [FEHLER, Build bricht ab]: SELECTOR gibt es nicht (Kompilierfehler, getestet mit Qt 6.12). Gemeint ist BLOCK::ALL bzw. SECTOR::ALL. Einfacher: als Zahl speichern, z.B. 0xFF für ALL (siehe REVIEW 2).
    // ui->cb_blockSelector->addItem("ALL", QVariant::fromValue(SELECTOR::ALL));
    // ui->cb_sectorSelector->addItem("ALL", QVariant::fromValue(SELECTOR::ALL));


    //SET Statusbar
    // REVIEW(27): QMainWindow hat schon eine Statusleiste: statusBar()->addPermanentWidget(statusLabel). setBaseSize() hat hier vertauschte Argumente (Breite, Höhe) und keine Wirkung -> entfernen.
    QStatusBar* p_statusBar = this->statusBar();
    // p_statusBar->setBaseSize(40,this->baseSize().width());
    p_statusBar->addPermanentWidget(statusLabel);
    this->setStatusBar(p_statusBar);

    //SET signals
    connect(&m_serialPort,&QSerialPort::errorOccurred,this,&MainWindow::serialPortStatusHandler);
    connect(this,&MainWindow::updateUISignal, this, &MainWindow::updateUI);
    emit updateUISignal();

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pb_scanDevices_clicked()
{
    ui->cb_serialDevices->clear();
    auto portList = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &port: portList) {
        if(port.manufacturer().length() > 0)
            ui->cb_serialDevices->addItem(port.portName() + "\t" + port.description() + port.manufacturer(), QVariant::fromValue(port));
    }

}


void MainWindow::on_pb_openDevices_clicked()
{
    m_serialPort.clearError();
    if(m_serialPort.isOpen()){
        m_serialPort.close();
        emit updateUISignal();
        return;
    }
    auto data = ui->cb_serialDevices->currentData();
    if(data.canConvert<QSerialPortInfo>() && !data.isNull()){
        m_serialPort.setPort(data.value<QSerialPortInfo>());
        m_serialPort.setBaudRate(QSerialPort::Baud115200);
        m_serialPort.setDataBits(QSerialPort::Data8);
        m_serialPort.setParity(QSerialPort::NoParity);
        m_serialPort.setStopBits(QSerialPort::OneStop);
        m_serialPort.setFlowControl(QSerialPort::NoFlowControl);
        if(m_serialPort.open(QIODevice::OpenModeFlag::ReadWrite)){
            QMessageBox::information(this,"Info","Serial Port has been opened");
            emit updateUISignal();
        }else{
            QMessageBox messageBox(this);
            messageBox.addButton(QMessageBox::StandardButton::Ok);
            messageBox.setText("Failed to open serial port ");
            messageBox.exec();
        }
}
}


void MainWindow::on_pb_readCommand_clicked()
{
// REVIEW(30): Noch leer. Vorschlag: eine Funktion `QByteArray buildCommand(...)` (testbar, siehe REVIEW 20), die aus den Feldern der Oberfläche einen Rahmen mit CRC baut. Read und Write rufen sie dann nur mit anderem Typ auf.

}


void MainWindow::on_pb_writeCommand_clicked()
{
    // REVIEW(31): Testcode: schickt nur das Zeichen "1". setWriteBufferSize(1) bremst unnötig, entfernen. Hier buildCommand() nutzen und den Rückgabewert von write() prüfen.
    char buffer[256] = {"1"};
    m_serialPort.setWriteBufferSize(1);
    auto writtenBytes = m_serialPort.write(buffer,1);
    qDebug() << writtenBytes;

}
void MainWindow::updateUI(){
    bool open = m_serialPort.isOpen();

    ui->gb_Commands->setEnabled(open);

    ui->pb_openDevices->setText(open ? "Disconnect" : "Connect");
    statusLabel->setText(!open ? "Disconnected" : "Connected to " + m_serialPort.portName());
    // emit updateUISignal();

}

void MainWindow::serialPortStatusHandler(QSerialPort::SerialPortError error){
    if(!m_serialPort.isOpen()) return;
    qDebug() << QString("Current Device has been disconnected with %1(%2)")
                    .arg(m_serialPort.errorString())
                    .arg(m_serialPort.error());

    using spe = QSerialPort::SerialPortError;
    switch (error) {
    // REVIEW(32): NoError kommt auch beim Zurücksetzen des Fehlers, das Log "successfull" ist irreführend (und Tippfehler). Wichtiger: Bei ResourceError (Kabel gezogen) Port schließen und updateUI() aufrufen, sonst zeigt die GUI weiter "Connected".
    case spe::ResourceError:
        m_serialPort.close();
        QMessageBox::critical(this, "Disconnected", QString("Current Device has been disconnected with %1(%2)")
                                                        .arg(m_serialPort.errorString())
                                                        .arg(m_serialPort.error()));
        break;
    case spe::NoError:
        qDebug() << "SerialPort operation successfull";
        break;
    default:
        // m_serialPort.close();
        QMessageBox::critical(this, "Disconnected", QString("Current Device has been disconnected with %1(%2)")
                                                        .arg(m_serialPort.errorString())
                                                        .arg(m_serialPort.error()));
        qDebug() << "Failed : " + m_serialPort.errorString();
        break;
    }
    emit updateUISignal();
};
