#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QProcess>
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QSettings>
#include <QVariant>
#include <QCloseEvent>
#include <QMessageBox>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    readSettings();
    ui->edtCodePath->setText(codePath);
    ui->edtLogPath->setText(logFile);
    ui->edtToolPath->setText(toolPath);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::makeTempTarget()
{
    targetDir = QDir().tempPath() + "/okl/";
    if (!QDir().exists(targetDir)) {
        QDir().mkdir(targetDir);
    }
}

void MainWindow::copyDicToTarget()
{
    QFile omDic(codePath + "/om.txt");
    QFile feDic(codePath + "/fe.txt");
    QFile beDic(codePath + "/be.txt");
    if (!QDir().exists(targetDir)) {
        qDebug() << "targetDir not exists: " << targetDir << Qt::endl;
        return;
    }
    QString omDicPath = targetDir + "/om.txt";
    QString feDicPath = targetDir + "/fe.txt";
    QString beDicPath = targetDir + "/be.txt";
    QFile::remove(omDicPath);
    QFile::remove(feDicPath);
    QFile::remove(beDicPath);

    if (omDic.exists())
        omDic.copy(omDicPath);
    if (feDic.exists())
        feDic.copy(feDicPath);
    if (beDic.exists())
        beDic.copy(beDicPath);
}

void MainWindow::copyLogToTarget()
{
    QFile log(logFile);
    QString logInTarget(targetDir + QFileInfo(logFile).fileName());
    QFile::remove(logInTarget);
    if (QDir().exists(targetDir) && log.exists()) {
        log.copy(logInTarget);
    }
}

void MainWindow::copyToolToTarget()
{
    QFile tool(toolPath);
    QFileInfo toolInfo(toolPath);
    QString toolInTarget(targetDir + toolInfo.fileName());
    QFile::remove(toolInTarget);
    if (QDir().exists(targetDir) && tool.exists()) {
        if (!tool.copy(toolInTarget)) {
            qDebug() << "copy " << tool.fileName() << " to " << toolInTarget << " failed" << Qt::endl;
        }
    }
}

void MainWindow::translateLog()
{
    QString toolInTarget(targetDir + QFileInfo(toolPath).fileName());
    QProcess *process = new QProcess(this);
    process->start(toolInTarget);
}

void MainWindow::restoreLog()
{
    QFile logRestore(targetDir + "log2restore.txt");
    QFileInfo logInfo(logFile), restoreInfo(logRestore);
    QString targetRetore(logInfo.absoluteDir().absolutePath() + "/" + restoreInfo.fileName());
    qDebug() << "copy restore log to : " << targetRetore << Qt::endl;
    QFile::remove(targetRetore);
    if (logRestore.exists()) {
        logRestore.copy(targetRetore);
    }
}

void MainWindow::readSettings()
{
    QSettings settings("APP-PROTOCOL", "Jun");
    settings.beginGroup("Group1");
    codePath = settings.value("codePath").toString();
    toolPath = settings.value("toolPath").toString();
    settings.endGroup();
    qDebug() << "readSettings: " << Qt::endl
             << "codePath:" << codePath << Qt::endl
             << "toolPath:" << toolPath << Qt::endl;
}

void MainWindow::writeSettings()
{
    QSettings settings("APP-PROTOCOL", "Jun");
    settings.beginGroup("Group1");
    settings.setValue("codePath", QVariant(codePath));
    settings.setValue("toolPath", QVariant(toolPath));
    settings.endGroup();
    qDebug() << "writeSettings: " << Qt::endl
             << "codePath:" << codePath << Qt::endl
             << "toolPath:" << toolPath << Qt::endl;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    writeSettings();
    event->accept();
}

void MainWindow::on_btnSelectTool_clicked()
{
    toolPath = QFileDialog::getOpenFileName(nullptr, "选择工具", "", "*.exe");
    ui->edtToolPath->setText(toolPath);
}

void MainWindow::on_btnOkl_clicked()
{
    if (logFile.isEmpty()) {
        QMessageBox::warning(this, "日志文件", "请先选择要转换的日志文件");
        return;
    }
    makeTempTarget();
    copyDicToTarget();
    copyLogToTarget();
    copyToolToTarget();
    translateLog();
    restoreLog();
}


void MainWindow::on_btnCodePath_clicked()
{
    codePath = QFileDialog::getExistingDirectory();
    ui->edtCodePath->setText(codePath);
}


void MainWindow::on_btnLogPath_clicked()
{
    logFile = QFileDialog::getOpenFileName(nullptr, "选择文件", "", "*.txt");
    ui->edtLogPath->setText(logFile);
}

