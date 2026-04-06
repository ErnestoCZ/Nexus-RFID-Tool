#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTableWidget>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QString>
#include <QStatusBar>
#include <QDebug>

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
    ui->cb_blockSelector->addItem("ALL", QVariant::fromValue(BLOCK::ALL));
    ui->cb_sectorSelector->addItem("ALL", QVariant::fromValue(SECTOR::ALL));


    //SET Statusbar
    QStatusBar* p_statusBar = new QStatusBar(this);
    p_statusBar->setBaseSize(40,this->baseSize().width());
    p_statusBar->addPermanentWidget(m_statusLabel);
    this->setStatusBar(p_statusBar);

    //SET Tabview
    //TAB Logger
    auto p_loggerLayout = new QGridLayout(ui->tabWidget);
    auto m_loggerTextEdit = new QTextEdit(this);
    m_loggerTextEdit->setSizePolicy(QSizePolicy::Policy::Expanding,QSizePolicy::Policy::Expanding);
    m_loggerTextEdit->setReadOnly(true);
    p_loggerLayout->addWidget(m_loggerTextEdit);
    ui->tab_Logger->setLayout(p_loggerLayout);

    //TAB Hexeditor


    //SET signals
    connect(&m_serialPort,&QSerialPort::errorOccurred,this,&MainWindow::serialPortStatusHandler);
    connect(&m_serialPort,&QSerialPort::readyRead,this,&MainWindow::onReadyRead);
    connect(this, &MainWindow::newLogEntry, this, &MainWindow::onNewLogEntry);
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
    char buffer[] = "Some Data";

    NexusCommand command{};
    size_t copySize = std::min(sizeof(command.data), sizeof(buffer));
    memcpy(command.data, buffer, copySize);
    command.data_size = static_cast<uint8_t>(copySize);
    command.crc8 = calculateCRC8(reinterpret_cast<uint8_t*>(&command), sizeof(command)-1);



    auto writtenBytes = m_serialPort.write(reinterpret_cast<const char*>(&command), sizeof(command));
    if(writtenBytes < static_cast<qint64>(sizeof(command))){
        qWarning() << "Not all bytes has been sent";
    }else{
        qDebug() << writtenBytes << " Bytes sent via Serial";
    }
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
void MainWindow::onReadyRead(){
    QByteArray incomingData = m_serialPort.readAll();
    QString message = QString::fromUtf8(incomingData);
    qDebug() << "Received : " << message;
};

