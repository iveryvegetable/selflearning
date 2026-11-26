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






















