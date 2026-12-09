#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QModbusTcpClient>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    InitMasterUI();
    InitSlaveUI();

}

MainWindow::~MainWindow()
{
    delete ui;
}

//初始化主站的UI
void MainWindow::InitMasterUI()
{
    //表格设置为10行，2列
    ui->tableMaster->setRowCount(10);
    ui->tableMaster->setColumnCount(2);

    QStringList hStrs;
    hStrs << "别名" << "数值";
    ui->tableMaster->setHorizontalHeaderLabels(hStrs);

    QStringList vStrs;
    vStrs << "0" << "1" << "2" << "3" << "4" << "5" << "6" << "7" << "8" << "9";
    ui->tableMaster->setVerticalHeaderLabels(vStrs);

    //初始化每个表格单元格的内容，否则返回nullptr
    for(int i=0 ; i < 10 ; ++i)
    {
        ui->tableMaster->setItem(i, 0, new QTableWidgetItem(""));
        ui->tableMaster->setItem(i, 1, new QTableWidgetItem(""));
    }

    //通讯方式下拉框
    ui->mType->addItem("SerialPort");
    ui->mType->addItem("TCP");

    //设置从站默认地址
    ui->mAddr->setText("1");
}

void MainWindow::InitSlaveUI()
{
    ui->tableSlave->setRowCount(10);
    ui->tableSlave->setColumnCount(2);

    QStringList hStrs;
    hStrs << "别名" << "数值";
    ui->tableSlave->setHorizontalHeaderLabels(hStrs);

    QStringList vStrs;
    vStrs<< "0" << "1" << "2" << "3" << "4" << "5" << "6" << "7" << "8" << "9";
    ui->tableSlave->setVerticalHeaderLabels(vStrs);

    for(int i=0 ; i<10 ; ++i)
    {
        ui->tableSlave->setItem(i, 0, new QTableWidgetItem(""));
        ui->tableSlave->setItem(i, 1, new QTableWidgetItem(""));
    }

    ui->sType->addItem("SerialPort");
    ui->sType->addItem("TCP");

    ui->sAddr->setText("1");

    //从站表类型下拉框，第二个参数把枚举存进 userData
    ui->sTable->addItem("线圈", QModbusDataUnit::Coils);
    ui->sTable->addItem("输入寄存器", QModbusDataUnit::InputRegisters);
    ui->sTable->addItem("离散输入", QModbusDataUnit::DiscreteInputs);
    ui->sTable->addItem("保持寄存器", QModbusDataUnit::HoldingRegisters);
}

void MainWindow::on_mType_currentTextChanged(const QString &arg1)
{
    if(ui->mType->currentText() == "TCP")
    {
        ui->mIP_COM->setText("127.0.0.1");
        ui->mPort->setText("4000");
    }
    else
    {
        ui->mIP_COM->setText("COM1");
        ui->mPort->setText("");
    }
    Q_UNUSED(arg1);

}

void MainWindow::on_sType_currentTextChanged(const QString &arg1)
{
    if(ui->sType->currentText() == "TCP")
    {
        ui->sIP_COM->setText("127.0.0.1");
        ui->sPort->setText("4000");
    }
    else
    {
        ui->sIP_COM->setText("COM2");
        ui->sPort->setText("");
    }
    Q_UNUSED(arg1);
}

void MainWindow::on_mConBtn_clicked()
{
    if(!m_masterConnected)
    {
        if(ui->mType->currentText() == "SerialPort")
        {
            auto *client = new QModbusRtuSerialClient(this);

            client->setConnectionParameter(QModbusDevice::SerialPortNameParameter, ui->mIP_COM->text());
            client->setConnectionParameter(QModbusDevice::SerialParityParameter, QSerialPort::EvenParity);
            client->setConnectionParameter(QModbusDevice::SerialBaudRateParameter, QSerialPort::Baud9600);
            client->setConnectionParameter(QModbusDevice::SerialDataBitsParameter, QSerialPort::Data8);
            client->setConnectionParameter(QModbusDevice::SerialStopBitsParameter, QSerialPort::OneStop);

            master = client;
        }
        else
        {
            auto *client = new QModbusTcpClient(this);

            client->setConnectionParameter(QModbusDevice::NetworkAddressParameter, ui->mIP_COM->text());
            client->setConnectionParameter(QModbusDevice::NetworkPortParameter, ui->mPort->text().toUInt());

            master = client;
        }

        master->setTimeout(1000);
        master->setNumberOfRetries(3);

        connect(master, &QModbusDevice::stateChanged, this, [this](QModbusDevice::State state) {
            m_masterConnected = (state == QModbusDevice::ConnectedState);
            ui->mConBtn->setText(m_masterConnected ? QStringLiteral("断开") : QStringLiteral("连接"));
            if (m_masterConnected)
                ui->statusbar->showMessage("Connect Success!", 3000);
        });


        connect(master, &QModbusClient::errorOccurred, this, [this](QModbusDevice::Error) {
            statusBar()->showMessage(master ? master->errorString() : QString(), 3000);
            ui->mConBtn->setText(QStringLiteral("连接"));
            m_masterConnected = false;
        });

        master->connectDevice();
    }
    else
    {
        if (master)
        {
            m_masterConnected = false;
            master->disconnect(this);    // 先切断回调
            master->disconnectDevice();  // 断开设备
            master->deleteLater();       // 延迟删除
            master = nullptr;
            ui->mConBtn->setText(QStringLiteral("连接"));
        }
    }
}

void MainWindow::on_m03Btn_clicked()
{
    if(master == nullptr)
    return;

    QModbusDataUnit mdu(QModbusDataUnit::HoldingRegisters, 0, 10);

    QModbusReply *reply = master->sendReadRequest(mdu, ui->mAddr->text().toUInt());
    if(!reply)
    {
        ui->statusbar->showMessage(master->errorString(), 5000);
        return;
    }

    if(reply->isFinished())
    {
        reply->deleteLater();
        return;
    }

    connect(reply, &QModbusReply::finished, this, [this, reply](){
        if(reply->error() == QModbusDevice::NoError)
            {
            const QModbusDataUnit unit = reply->result();

            for(int i = 0; i < int(unit.valueCount());++i)
            {
                const quint16 v =  unit.value(i);
                if(QTableWidgetItem *cell = ui->tableMaster->item(unit.startAddress() + i, 1))
                    cell->setText(QString::number(v));
            }
            ui->statusbar->showMessage("ReadHoldingRegisters Success!", 5000);
        }
        else
        {
            ui->statusbar->showMessage(reply->errorString(), 5000);
        }

        reply->deleteLater();
    });
}

























