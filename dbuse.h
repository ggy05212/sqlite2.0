#ifndef DBUSE_H
#define DBUSE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <QSqlError>
#include <QDebug>
#include <QFile>
#include <QMessageBox>

class DBuse : public QObject
{
    Q_OBJECT
public:
    static DBuse* getInstance();    //获取实例

    // 适配SQLite
    bool createDatabaseIfNotExists(const QString& dbFilePath);

    // 适配SQLite：仅需指定数据库文件路径
    bool openConnection(const QString& dbFilePath = "./vehicle_fault.db");

    void closeConnection();         //关闭连接
    QSqlDatabase getDatabase();     //获取数据库
    bool isDatabaseEmpty();         //检查是否为空数据库
    bool createAllTables();         //初始化车型表格
    bool insertTestData();          //插入测试数据
    QString getConnName() const { return m_connName; }

    bool createTableByEquipmentName(const QString& equipmentName);//创建设备表

    bool createTableByPhenomenon(const QString& Phenomenon);//创建现象表

private:
    explicit DBuse(QObject *parent = nullptr); //构造函数
    ~DBuse();//析构函数
    DBuse(const DBuse&) = delete;       //禁用拷贝
    DBuse& operator=(const DBuse&) = delete;     //禁用运算符

    static DBuse* m_instance;
    QSqlDatabase m_db;
    const QString m_connName = "VehicleErrorDataBase";

public slots:
};

#endif // DBUSE_H
