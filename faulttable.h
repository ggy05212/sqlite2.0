#ifndef FAULTTABLE_H
#define FAULTTABLE_H

#include <QWidget>
#include"dbuse.h"
#include <QPushButton>
#include <QUuid>
#include <QModelIndex>
#include<QMenu>
#include<QAction>
#include<QMessageBox>
#include <QContextMenuEvent>
#include <QEvent>
namespace Ui {
class FaultTable;
}

class FaultTable : public QWidget
{
    Q_OBJECT

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    bool event(QEvent *event) override;


public:
    explicit FaultTable(QWidget *parent = nullptr);
    ~FaultTable() override;

    // 初始化
    bool initDatabase();       // 初始化数据库
    void initFaultTable();     // 初始化故障表格
    void initComboBoxData();   // 初始化下拉框数据
    void initSignalSlots();    // 初始化信号槽绑定

    // 数据加载
    bool loadVehicleData();    // 加载车型数据
    bool loadEquipmentData();  // 加载设备数据
    bool loadEquipmentDataByVehicle(const QString &vehicleName);//根据车型加载设备
    void onVehicleChanged(int index);

    // 筛选查询
    void filterFaultData(const QString &vehicle, const QString &equipment,const QString &faultPhenomenon); // 筛选故障数据
    void renderFaultTable(QSqlQuery &query); // 渲染故障表格


    //添加功能
    bool addVehicle(const QString &vehicleName); // 新增车型
    bool addEquipment(const QString &vehicleName, const QString &equipmentName, const QString &faultPhenomenon); // 新增设备
    QString generateUuid();
    bool addFaultPart(const QString &vehicleName, const QString &equipmentName,
                      const QString &partName, const QString &faultReason,
                      const QString &repairSuggest, int faultProbability);

    //删除功能
    bool deleteFaultPart(const QString &partId);


    //Tab2初始化
    void initFaulTable2();
    void initComboBoxData2();
    bool loadVehicleData_2();
    void initSignalSlots_2();

    //数据加载
    void onVehicleChanged_2(int index);
    bool loadEquipmentDataByVehicle_2(const QString &vehicleName);//根据车型加载设备



    //筛选查询
    void filterFaultData_2(const QString &vehicle, const QString &equipment,const QString &faultPhenomenon); // 筛选故障数据
    void renderFaultTable_2(QSqlQuery &query);

private slots:
    void onComboBoxChanged();

    void onComboBoxChanged_2();

    void on_commitbutton_clicked();

    void on_pushButton_clicked();

    void onTableWidgetDeleteFault();




private:
    Ui::FaultTable *ui;
    DBuse *m_dbInstance;
    QMenu *m_tableRightMenu;
    QAction *m_deleteAction;
    QModelIndex m_rightClickedIndex;
    QString m_currentPartId;


};

#endif // FAULTTABLE_H
