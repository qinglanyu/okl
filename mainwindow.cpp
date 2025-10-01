#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QProcess>
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    codePath = QFileDialog::getExistingDirectory();
    ui->codePath->setText(codePath);
}


void MainWindow::on_pushButton_2_clicked()
{
    logFile = QFileDialog::getOpenFileName(nullptr, "选择文件", "", "*.txt");
    ui->logPath->setText(logFile);
}


void MainWindow::on_pushButton_3_clicked()
{
    QFile omDic(codePath + "om.txt");
    QFile feDic(codePath + "fe.txt");
    QFile beDic(codePath + "be.txt");
    QFile log(logFile);
    QFile okl(toolPath);
    QFileInfo logFileInfo(logFile);
    QString targetDir = logFileInfo.dir().absolutePath() + "/dics/";
    if (QDir().mkdir(targetDir)) {
        if (omDic.exists())
            omDic.copy(targetDir);
        if (feDic.exists())
            feDic.copy(targetDir);
        if (beDic.exists())
            beDic.copy(targetDir);
        if (okl.exists())
            okl.copy(targetDir);
        if (log.exists())
            log.copy(targetDir);
        QProcess *process = new QProcess(this);
        process->start(toolPath);
    }
}


void MainWindow::on_btnSelectTool_clicked()
{
    toolPath = QFileDialog::getOpenFileName(nullptr, "选择工具", "", "*.exe");
    ui->tool->setText(toolPath);
}

