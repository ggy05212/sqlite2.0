#include "dbuse.h"
#include <QMutex>
#include <QMutexLocker>
#include <QFileInfo>
#include <QDir>
#include <QRegularExpression>
#include <QRegularExpressionMatch>

// 静态单例实例初始化
DBuse* DBuse::m_instance = nullptr;

// 获取单例实例（加线程锁）
DBuse *DBuse::getInstance()
{
    static QMutex mutex;
    QMutexLocker locker(&mutex);
    if(m_instance == nullptr){
        m_instance = new DBuse();
    }
    return m_instance;
}

// 适配SQLite：创建数据库（文件不存在则自动创建，仅做路径检查）
bool DBuse::createDatabaseIfNotExists(const QString& dbFilePath)
{
    // SQLite无需提前创建数据库，只需确保目录存在
    QFileInfo dbFileInfo(dbFilePath);
    QDir dbDir = dbFileInfo.absoluteDir();

    // 如果目录不存在，创建目录
    if (!dbDir.exists() && !dbDir.mkpath(".")) {
        qCritical() << "创建数据库目录失败：" << dbDir.absolutePath();
        QMessageBox::critical(nullptr, "数据库错误", "无法创建数据库目录：\n" + dbDir.absolutePath());
        return false;
    }

    qDebug() << "SQLite数据库文件路径检查完成：" << dbFilePath;
    return true;
}

// 打开SQLite数据库连接
bool DBuse::openConnection(const QString& dbFilePath)
{
    // ========== 先确保数据库目录存在 ==========
    if (!createDatabaseIfNotExists(dbFilePath)) {
        return false;
    }

    // ========== 连接逻辑 ==========
    // 关闭旧连接
    if(QSqlDatabase::contains(m_connName)){
        m_db = QSqlDatabase::database(m_connName);
        if(m_db.isOpen() && m_db.isValid()){
            qDebug() << "SQLite连接已存在且有效，直接使用：" << dbFilePath;
            return true;
        }else{
            m_db.close();
            QSqlDatabase::removeDatabase(m_connName);
        }
    }

    // 创建SQLite连接（驱动改为QSQLITE）
    m_db = QSqlDatabase::addDatabase("QSQLITE", m_connName);
    m_db.setDatabaseName(dbFilePath); // 指定数据库文件路径

    // 打开连接
    bool isOk = m_db.open();
    if(!isOk)
    {
        qDebug() << "SQLite 连接失败：" << m_db.lastError().text();
        QMessageBox::critical(nullptr, "数据库错误", "连接SQLite失败：\n" + m_db.lastError().text());
        return false;
    }

    // 关键：开启SQLite外键约束（默认关闭）
    QSqlQuery query(m_db);
    query.exec("PRAGMA foreign_keys = ON;");
    qDebug() << "SQLite 连接成功，文件路径：" << dbFilePath;
    return true;
}

// 关闭数据库连接
void DBuse::closeConnection()
{
    if(m_db.isValid() && m_db.isOpen())
    {
        m_db.close();
        qDebug() << "SQLite 数据库连接已关闭，连接名：" << m_connName;
        QSqlDatabase::removeDatabase(m_connName);
    }
}

// 获取数据库对象
QSqlDatabase DBuse::getDatabase()
{
    return m_db;
}

// 判断数据库是否为空
bool DBuse::isDatabaseEmpty()
{
    if(!m_db.isValid() || !m_db.isOpen())
    {
        qDebug() << "【数据库状态】未成功连接SQLite，无法查询数据表";
        return true;
    }

    QSqlQuery query(m_db);
    // SQLite查询表的语法（适配information_schema）
    QString sql = "SELECT name FROM sqlite_master WHERE type='table' AND name NOT LIKE 'sqlite_%';";
    bool execOk = query.exec(sql);

    if(!execOk)
    {
        qDebug() << "查询数据表失败：" << query.lastError().text();
        return true;
    }

    QStringList tableNames;
    while(query.next())
    {
        QString tableName = query.value(0).toString();
        tableNames.append(tableName);
    }

    if(tableNames.isEmpty())
    {
        qDebug() << "【数据库表信息】当前SQLite数据库：" << m_db.databaseName() << " → 无任何数据表";
        return true;
    }
    else
    {
        qDebug() << "【数据库表信息】当前SQLite数据库：" << m_db.databaseName();
        qDebug() << "数据表总数：" << tableNames.size();
        qDebug() << "所有数据表名称：" << tableNames;
        return false;
    }
}

// 构造函数
DBuse::DBuse(QObject *parent) : QObject(parent)
{
    // 延迟初始化
}

// 析构函数
DBuse::~DBuse()
{
    closeConnection();
}

// 创建所有表（最终修复版：移除所有注释，确保单语句执行）
bool DBuse::createAllTables()
{
    if(!m_db.isOpen() || !m_db.isValid())
    {
        QMessageBox::warning(nullptr, "执行失败", "数据库未连接，无法创建数据表！");
        return false;
    }

    QSqlQuery query(m_db);
    m_db.transaction();

    // ========== 1. 创建车辆表 ==========
    QString sql_vehicle = "CREATE TABLE IF NOT EXISTS vehicle ("
                          "vehicle_id VARCHAR(32) NOT NULL, "
                          "vehicle_name VARCHAR(100) NOT NULL, "
                          "equipment_name VARCHAR(100) NOT NULL, "
                          "PRIMARY KEY (vehicle_id)"
                          ");";


    // 执行建表（逐个执行，确保单语句）
    bool ok1 = query.exec(sql_vehicle);
    if (!ok1) {
        qCritical() << "车辆表创建失败：" << query.lastError().text();
    }



    // 事务提交/回滚
    if(ok1)
    {
        m_db.commit();
        return true;
    }
    else
    {
        m_db.rollback();
        QString errMsg = "";
        if(!ok1) errMsg += "车辆表：" + query.lastError().text() + "\n";
        qDebug() << "数据表创建失败：" << errMsg;
        QMessageBox::critical(nullptr, "创建失败", "数据表创建失败：\n" + errMsg);
        return false;
    }
}

// 插入测试数据（优化：去除设备名的引号）
bool DBuse::insertTestData()
{
    if(!m_db.isOpen() || !m_db.isValid())
    {
        QMessageBox::warning(nullptr, "执行失败", "数据库未连接，无法插入测试数据！");
        return false;
    }

    QSqlQuery query(m_db);
    m_db.transaction();
    bool isAllOk = true;

    QStringList sqlVehicleList = {
        "INSERT OR IGNORE INTO vehicle (vehicle_id, vehicle_name,equipment_name) VALUES ('V001', '操控车','数据记录仪');",
        "INSERT OR IGNORE INTO vehicle (vehicle_id, vehicle_name,equipment_name) VALUES ('V002', '巡检车','定位终端');"
    };

    for(const QString& sql : sqlVehicleList){
        if(!query.exec(sql)){
            isAllOk = false;
            qDebug() << "[车辆表] 插入失败：" << sql << "错误：" << query.lastError().text();
            break; // 插入失败直接终止
        }
    }

    // ========== 2. 提取设备名（去重+清理特殊字符） ==========
    QSet<QString> equipmentNames;
    // 存储设备名和对应车辆ID的映射（用于后续插入设备表数据）
    QMap<QString, QString> equipVehicleMap;
    if (isAllOk) {
        // 先查询所有车辆数据，建立设备名-车辆ID的关联
        QString selectAllSql = "SELECT vehicle_id, equipment_name FROM vehicle;";
        if (query.exec(selectAllSql)) {
            while (query.next()) {
                QString vehicleId = query.value(0).toString().trimmed();
                QString equipName = query.value(1).toString().trimmed()
                        .replace("\"", "").replace("'", "");
                if (!equipName.isEmpty()) {
                    equipmentNames.insert(equipName);
                    equipVehicleMap.insert(equipName, vehicleId); // 绑定设备名和对应车辆ID
                    qDebug() << "提取到设备名：" << equipName << "，关联车辆ID：" << vehicleId;
                }
            }
        } else {
            isAllOk = false;
            qDebug() << "查询车辆数据失败：" << query.lastError().text();
        }
    }

    // ========== 3. 创建设备表 ==========
    if(isAllOk && !equipmentNames.isEmpty()){
        qDebug() << "开始创建设备表，共" << equipmentNames.size() << "个设备名";
        for(const QString& equipName : equipmentNames){
            qDebug() << "调用createTableByEquipmentName，设备名：" << equipName;
            if(!createTableByEquipmentName(equipName)){
                isAllOk = false;
                break;
            }
        }
    } else if (equipmentNames.isEmpty()) {
        qDebug() << "警告：未提取到任何equipment_name，跳过创建设备表";
        isAllOk = false;
    }

    // ========== 4. 新增：往每个设备表插入测试数据 ==========
    // 准备各设备表的测试故障数据（可根据需求扩展）
    QMap<QString, QString> equipFaultMap;
    equipFaultMap["数据记录仪"] = "屏幕无显示，无法存储数据"; // 数据记录仪的测试故障
    equipFaultMap["定位终端"] = "GPS信号丢失，定位偏差大于10米"; // 定位终端的测试故障

    if(isAllOk && !equipmentNames.isEmpty()){
        qDebug() << "开始往设备表插入测试数据，共" << equipmentNames.size() << "个设备表";
        for(const QString& equipName : equipmentNames){
            QString vehicleId = equipVehicleMap.value(equipName); // 获取关联的车辆ID
            QString faultPhenomenon = equipFaultMap.value(equipName, "无测试故障数据"); // 获取故障现象

            // 构建插入设备表的SQL（中文表名用反引号包裹）
            QString tableName = equipName;
            QString insertEquipSql = QString(
                        "INSERT OR IGNORE INTO `%1` (vehicle_id, equipment_name, fault_phenomenon) "
                        "VALUES (?, ?, ?);"
                        ).arg(tableName);

            // 参数绑定插入，避免中文乱码/语法错误
            query.prepare(insertEquipSql);
            query.bindValue(0, vehicleId);
            query.bindValue(1, equipName);
            query.bindValue(2, faultPhenomenon);

            if(!query.exec()){
                isAllOk = false;
                qDebug() << "[设备表] 插入失败：" << tableName << "错误：" << query.lastError().text();
                break;
            } else {
                qDebug() << "[设备表] 插入成功：" << tableName << "，影响行数：" << query.numRowsAffected();
            }
        }
    }

    // ========== 5. 事务提交/回滚 ==========
    if(isAllOk)
    {
        m_db.commit();
        QMessageBox::information(nullptr, "插入成功",
                                 QString("测试数据插入完成！\n插入%1条车辆数据，创建%2个设备表，插入%3条设备故障数据")
                                 .arg(sqlVehicleList.size()).arg(equipmentNames.size()).arg(equipmentNames.size()));
        return true;
    }
    else
    {
        m_db.rollback();
        QMessageBox::critical(nullptr, "插入失败", "测试数据插入/设备表创建失败：\n" + query.lastError().text());
        return false;
    }
}

// 创建设备表函数（核心修复：SQL语法+表名规范化）
bool DBuse::createTableByEquipmentName(const QString &equipmentName)
{
    if(!m_db.isOpen()||!m_db.isValid()){
        qCritical() << "数据库未连接，无法创建设备表：" << equipmentName;
        return  false;
    }

    QString tableName = equipmentName;

    // 修复2：SQL语句补充分号，优化格式（去除多余换行，避免解析问题）
    QString createSql = QString(
                "CREATE TABLE IF NOT EXISTS %1 ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                "vehicle_id VARCHAR(32) NOT NULL, "
                "equipment_name VARCHAR(100) NOT NULL, "
                "fault_phenomenon VARCHAR(100) NOT NULL, "
                "FOREIGN KEY (vehicle_id) REFERENCES vehicle (vehicle_id) "
                "ON DELETE RESTRICT ON UPDATE CASCADE"
                ");"
                ).arg(tableName);

    // 调试：打印最终执行的SQL
    qDebug() << "执行建表SQL：" << createSql;

    QSqlQuery query(m_db);
    bool ok = query.exec(createSql);
    if (ok) {
        qDebug() << "设备表创建成功：" << tableName << "(原设备名：" << equipmentName << ")";
        return true;
    } else {
        qCritical() << "设备表创建失败：" << tableName << "错误：" << query.lastError().text();
        return false;
    }
}

bool DBuse::createTableByPhenomenon(const QString &Phenomenon)
{

}


