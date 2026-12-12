#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QModbusClient>
#include <QModbusServer>
#include <QModbusTCPClient>
#include <QModbusTcpServer>
#include <QModbusRtuSerialClient>
#include <QModbusRtuSerialServer>
#include <QModbusDataUnit>
#include <QModbusDataUnitMap>
#include <QSerialPort>
#include <QStatusBar>
#include <QModbusReply>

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
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;

    void InitMasterUI();

    void InitSlaveUI();

    QModbusClient *master = nullptr;//主站基类指针
    bool m_masterConnected = false;

    QModbusServer *slave = nullptr;//从站基类指针
    bool m_slaveRunning = false;//从站运行状态标志

private slots:
    void on_mType_currentTextChanged(const QString &arg1);
    void on_sType_currentTextChanged(const QString &arg1);

    void on_mConBtn_clicked();
    void on_m03Btn_clicked();
    void on_m06Btn_clicked();
    void on_m16Btn_clicked();

    void on_sConBtn_clicked();
    void on_tableSlave_cellChanged(int row, int column);
    void on_sTable_currentIndexChanged(int index);
};
#endif // MAINWINDOW_H
