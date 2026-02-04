#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("故障库管理系统");
    m_FaultTable = new FaultTable;
    ui->gridLayout->addWidget(m_FaultTable);

}

MainWindow::~MainWindow()
{
    delete ui;
}
