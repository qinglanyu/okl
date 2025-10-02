#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

class QCloseEvent;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void makeTempTarget(void);
    void copyDicToTarget(void);
    void copyLogToTarget(void);
    void copyToolToTarget(void);
    void translateLog(void);
    void restoreLog(void);

    void readSettings(void);
    void writeSettings(void);
    void closeEvent(QCloseEvent *event);

private slots:
    void on_btnSelectTool_clicked();

    void on_btnOkl_clicked();

    void on_btnCodePath_clicked();

    void on_btnLogPath_clicked();

private:
    Ui::MainWindow *ui;
    QString codePath;
    QString logFile;
    QString restoreLogFile;
    QString toolPath;
    QString targetDir;
};
#endif // MAINWINDOW_H
