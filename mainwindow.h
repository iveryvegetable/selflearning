#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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

private slots:
    void on_mType_currentTextChanged(const QString &arg1);
    void on_sType_currentTextChanged(const QString &arg1);

};
#endif // MAINWINDOW_H
