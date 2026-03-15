#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTableWidget>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QString>
#include <QStatusBar>
#include <QDebug>
#include "common_defs.h"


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
    ui->lineEdit_Key->setPlaceholderText("Enter here the Key (default is FF:FF:FF:FF:FF:FF)");

    //SET UI OPTIONS
    for (int var = 0; var < 16; ++var) {
        ui->cb_sectorSelector->addItem(QString::number(var),var);
    }
    for (int var = 0; var < 4; ++var) {
        ui->cb_blockSelector->addItem(QString::number(var),var);
    }
    ui->cb_blockSelector->addItem("ALL", QVariant::fromValue(SELECTOR::ALL));
    ui->cb_sectorSelector->addItem("ALL", QVariant::fromValue(SELECTOR::ALL));


    //SET Statusbar
    QStatusBar* p_statusBar = new QStatusBar(this);
    p_statusBar->setBaseSize(40,this->baseSize().width());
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
    foreach (const auto &port, portList) {
        if(port.manufacturer().length() > 0)
            ui->cb_serialDevices->addItem(port.portName() + "\t" + port.description() + port.manufacturer(), QVariant::fromValue(port));
    }

}


void MainWindow::on_pb_openDevices_clicked()
{
    if(m_serialPort.isOpen()){
        m_serialPort.close();
        emit updateUISignal();
        return;
    }
    auto data = ui->cb_serialDevices->currentData();
    if(data.canConvert<QSerialPortInfo>()){
        try {
            m_serialPort.setPort(data.value<QSerialPortInfo>());
            m_serialPort.setBaudRate(QSerialPort::Baud115200);
            m_serialPort.setDataBits(QSerialPort::Data8);
            m_serialPort.setParity(QSerialPort::NoParity);
            m_serialPort.setStopBits(QSerialPort::OneStop);
            m_serialPort.setFlowControl(QSerialPort::NoFlowControl);
            if(m_serialPort.open(QIODevice::OpenModeFlag::ReadWrite)){
                qDebug("Opened Port");
                emit updateUISignal();
            }else{
                qDebug() << "Failed : " + m_serialPort.errorString();
            };
        } catch (...) {
            m_serialPort.close();
        }

    }
}


void MainWindow::on_pb_readCommand_clicked()
{

}


void MainWindow::on_pb_writeCommand_clicked()
{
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

}

void MainWindow::serialPortStatusHandler(QSerialPort::SerialPortError error){

    using spe = QSerialPort::SerialPortError;
    switch (error) {
    case spe::NoError:
        qDebug() << "SerialPort operation successfull";
        break;
    default:
        qDebug() << "Failed : " + m_serialPort.errorString();
        break;
    }

};
