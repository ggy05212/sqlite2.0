#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include"faulttable.h"
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    FaultTable* m_FaultTable;
};

#endif // MAINWINDOW_H
