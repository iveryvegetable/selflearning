#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QModbusClient>
#include <QModbusTCPClient>
#include <QModbusRtuSerialClient>
#include <QModbusDataUnit>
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

    QModbusClient *master = nullptr;
    bool m_masterConnected = false;

private slots:
    void on_mType_currentTextChanged(const QString &arg1);
    void on_sType_currentTextChanged(const QString &arg1);

    void on_mConBtn_clicked();
    void on_m03Btn_clicked();
    void on_m06Btn_clicked();
    void on_m16Btn_clicked();
};
#endif // MAINWINDOW_H
