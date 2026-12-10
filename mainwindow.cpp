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
    //初始化从站UI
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
    //主站连接方式初始值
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
    //从站连接方式初始值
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
    //主站连接
    if(!m_masterConnected)
    {
        //设置参数端口名、奇偶校验、波特率、数据位、停止位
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

//设置03功能码 读
void MainWindow::on_m03Btn_clicked()
{
    //安全检查，如果没创建主对象（没点连接），直接退出
    if(master == nullptr)
    return;

    //读“保持寄存器”，起始地址 0，连续读 10 个
    QModbusDataUnit mdu(QModbusDataUnit::HoldingRegisters, 0, 10);

    //发读请求（异步），并把从站地址转成无符号整型传进去
    QModbusReply *reply = master->sendReadRequest(mdu, ui->mAddr->text().toUInt());

    //防御性编程 如果凭据为空 说明请求未成功发送 报错并返回
    if(!reply)
    {
        ui->statusbar->showMessage(master->errorString(), 5000);
        return;
    }

    //防范极端情况 如果请求过快，在绑定信号前完成，则销毁凭据并退出
    if(reply->isFinished())
    {
        reply->deleteLater();
        return;
    }

    //绑定信号 等请求完成时执行大括号内逻辑
    connect(reply, &QModbusReply::finished, this, [this, reply](){
        //如果通信没报错
        if(reply->error() == QModbusDevice::NoError)
            {
            //从凭证中提取真正的数据对象
            const QModbusDataUnit unit = reply->result();

            for(int i = 0; i < int(unit.valueCount());++i)
            {
                const quint16 v =  unit.value(i);

                //安全防护，先判断表格单元格是否存在，存在再写入文字
                if(QTableWidgetItem *cell = ui->tableMaster->item(unit.startAddress() + i, 1))
                    cell->setText(QString::number(v));
            }
            //成功提示
            ui->statusbar->showMessage("ReadHoldingRegisters Success!", 5000);
        }
        else
        {
            //报错提示
            ui->statusbar->showMessage(reply->errorString(), 5000);
        }

        //在回调函数里销毁凭据
        reply->deleteLater();
    });
}

void MainWindow::on_m06Btn_clicked()
{
    //06功能码 写单个
    if(master == nullptr)
        return;

    //准备要写入的值，这里设为666
    QVector<quint16> vec;
    vec.push_back(666);


    //保持寄存器，从地址 3 开始写，写入的内容是vec
    QModbusDataUnit mdu(QModbusDataUnit::HoldingRegisters, 3, vec);

    //发写请求
    QModbusReply *reply = master->sendWriteRequest(mdu, ui->mAddr->text().toUInt());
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


    //等待从站响应
    connect(reply, &QModbusReply::finished, this, [this, reply](){
        if(reply->error() == QModbusDevice::NoError)
            {
            //06 的响应是回显，所以 unit.value(0) 就是666
            const QModbusDataUnit unit = reply->result();
            const quint16 v = unit.value(0);

            //把值更新到表格对应行
            if(QTableWidgetItem *cell = ui->tableMaster->item(unit.startAddress(), 1))
                cell->setText(QString::number(v));

            ui->statusbar->showMessage("WriteSingleRegister Success", 5000);
        }
        else
        {
            ui->statusbar->showMessage(reply->errorString(), 5000);
        }

        reply->deleteLater();
    });
}

void MainWindow::on_m16Btn_clicked()
{
    //安全检查
    if(master == nullptr)
        return;

    //vector装数据
    QVector<quint16> vec;

    for(int i = 0; i < 10; ++i)
    {
        QTableWidgetItem *cell = ui->tableMaster->item(i, 1);
        QString text = cell ? cell->text() : QString();

        if(text.isEmpty())
            text = "0";


        //把字符串转成数字
        bool ok = false;
        const quint16 v = text.toUShort(&ok);
        //合法检测
        if(!ok)
        {
            ui->statusbar->showMessage(QStringLiteral("第 %1 行的值不合法（需要0~65535）").arg(i),5000);
            return;
        }
        vec.push_back(v);
    }

    QModbusDataUnit mdu(QModbusDataUnit::HoldingRegisters, 0, vec);

    //发送写请求
    QModbusReply *reply = master->sendWriteRequest(mdu, ui->mAddr->text().toUInt());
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
        if (reply->error() == QModbusDevice::NoError)
        {
            const QModbusDataUnit unit = reply->result();

            // 16 功能码的响应没有回显数据，只告诉你写成功了
            // 这里用 QString::arg() 把地址和数量填进提示字符串里
            ui->statusbar->showMessage(
                QString("WriteMultipleRegisters  %1 , %2  Success!")
                    .arg(unit.startAddress())     // 起始地址 0
                    .arg(unit.valueCount()),      // 数量 10
                5000);
        }
        else
        {
            ui->statusbar->showMessage(reply->errorString(), 5000);
        }

        reply->deleteLater();
    });
}

































