#include "faulttable.h"
#include "ui_faulttable.h"
#include<QTimer>
#include <QEvent>
#include <QGroupBox>
FaultTable::FaultTable(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FaultTable)
{
    ui->setupUi(this);

    ui->groupBox->installEventFilter(this);
    ui->groupBox_2->installEventFilter(this);
    ui->groupBox_3->installEventFilter(this);


    int shrinkHeight = 25;
    ui->groupBox->setMinimumHeight(shrinkHeight);
    ui->groupBox->setMaximumHeight(shrinkHeight);
    ui->groupBox_2->setMinimumHeight(shrinkHeight);
    ui->groupBox_2->setMaximumHeight(shrinkHeight);
    ui->groupBox_3->setMinimumHeight(shrinkHeight);
    ui->groupBox_3->setMaximumHeight(shrinkHeight);

    // 2. 初始化核心模块（按依赖顺序）
    initFaultTable();          // 先初始化表格结构

    initFaulTable2();

    if (initDatabase()) {      // 再初始化数据库
        initComboBoxData();    // 数据库成功后加载下拉框

        initComboBoxData2();

        initSignalSlots();     // 最后绑定信号槽

        initSignalSlots_2();

        // 初始加载全量数据（可选：默认显示所有故障）
        filterFaultData("", "","");

        filterFaultData_2("", "","");


    }
    m_tableRightMenu = new QMenu(this);
    m_deleteAction = new QAction("删除当前故障数据", this);
    connect(m_deleteAction, &QAction::triggered, this, &FaultTable::onTableWidgetDeleteFault);



}

FaultTable::~FaultTable()
{
    delete ui;
}


//初始化数据库
bool FaultTable::initDatabase()
{
    // 获取数据库操作单例对象
    m_dbInstance  = DBuse::getInstance();
    if (nullptr == m_dbInstance)
    {
        qCritical() << "数据库单例对象获取失败，程序退出！";
        return false;
    }

    // 1. 尝试建立数据库连接
    const bool connOk = m_dbInstance->openConnection();
    if (!connOk)
    {
        qCritical() << "数据库连接失败！";
        return false;
    }

    // 2. 判断当前数据库是否为空库(无数据表)，并打印所有表名
    const bool isDbEmpty = m_dbInstance->isDatabaseEmpty();
    if (isDbEmpty)
    {
        qInfo() << "当前数据库是空库，无任何数据表，开始执行建表操作...";
        // 空库时才执行建表，非空库跳过建表，避免重复建表报错
        const bool createOk = m_dbInstance->createAllTables();
        if (createOk)
        {
            qInfo() << "所有数据表创建成功！";
            m_dbInstance->insertTestData();

        }
        else
        {
            qCritical() << "数据表创建失败！";
        }
    }
    else
    {
        qInfo() << "当前数据库已存在数据表，表信息如上 ↑，无需重复建表";
    }
    return true;
}


//初始化FaultTable1
void FaultTable::initFaultTable()
{
    // 表格表头配置（抽离成常量，便于修改）
    const QStringList headers = {
        "序号", "名称", "故障现象", "故障原因",
        "维修", "可能性", "权重"
    };

    // 基础配置
    ui->tableWidget->setColumnCount(headers.size());
    ui->tableWidget->setHorizontalHeaderLabels(headers);
    ui->tableWidget->setColumnCount(headers.size() + 1);//新增隐藏数据列
    ui->tableWidget->setColumnHidden(7, true);


    // 交互优化
//    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows); // 整行选中
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);  // 禁止编辑
    ui->tableWidget->setAlternatingRowColors(true); // 隔行变色（增强可读性）
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);    // 最后一列自适应
    ui->tableWidget->verticalHeader()->setVisible(false); // 隐藏垂直序号列（用自定义序号代替）

    // 表头自适应调整
    for (int i = 0; i < headers.size() - 1; ++i) {
        ui->tableWidget->horizontalHeader()->setSectionResizeMode(i, QHeaderView::ResizeToContents);
    }
}

void FaultTable::initFaulTable2(){
    // 表格表头配置（抽离成常量，便于修改）
    const QStringList headers = {
        "序号", "名称", "故障现象", "故障原因",
        "维修", "可能性", "权重"
    };

    // 基础配置
    ui->tableWidget_2->setColumnCount(headers.size());
    ui->tableWidget_2->setHorizontalHeaderLabels(headers);
    ui->tableWidget_2->setColumnCount(headers.size() + 1);//新增隐藏数据列
    ui->tableWidget_2->setColumnHidden(7, true);


    // 交互优化
    ui->tableWidget_2->setSelectionBehavior(QAbstractItemView::SelectRows); // 整行选中
    ui->tableWidget_2->setEditTriggers(QAbstractItemView::NoEditTriggers);  // 禁止编辑
    ui->tableWidget_2->setAlternatingRowColors(true); // 隔行变色（增强可读性）
    ui->tableWidget_2->horizontalHeader()->setStretchLastSection(true);    // 最后一列自适应
    ui->tableWidget_2->verticalHeader()->setVisible(false); // 隐藏垂直序号列（用自定义序号代替）

    // 表头自适应调整
    for (int i = 0; i < headers.size() - 1; ++i) {
        ui->tableWidget_2->horizontalHeader()->setSectionResizeMode(i, QHeaderView::ResizeToContents);
    }
}

//初始化下拉框tab1 cboVehicle cboEquipment
void FaultTable::initComboBoxData()
{
    // 先清空下拉框，避免重复加载数据
    ui->cboVehicle->clear();
    ui->cboEquipment->clear();
    // 添加默认提示项（索引0为提示，绑定空数据，关键修复！）
    ui->cboVehicle->addItem("请选择车型", QVariant(""));
    ui->cboEquipment->addItem("请选择设备", QVariant(""));
    ui->cboEquipment->setEnabled(false);    //先选中车型

    // 只加载车型数据，设备数据由车型选中后联动加载
    bool vehicleLoadOk = loadVehicleData();
    if (vehicleLoadOk)
    {
        qInfo() << "下拉框-车型数据加载成功！";
    }
    else
    {
        qWarning() << "下拉框-车型数据加载失败！";
    }
}


void FaultTable::initComboBoxData2(){
    // 先清空下拉框，避免重复加载数据
    ui->cboVehicle_2->clear();
    ui->cboEquipment_2->clear();

    // 添加默认提示项（索引0为提示，绑定空数据，关键修复！）
    ui->cboVehicle_2->addItem("请选择车型", QVariant(""));
    ui->cboEquipment_2->addItem("请选择设备", QVariant(""));
    ui->cboEquipment_2->setEnabled(false);    //先选中车型

    // 只加载车型数据，设备数据由车型选中后联动加载
    bool vehicleLoadOk = loadVehicleData_2();
    if (vehicleLoadOk)
    {
        qInfo() << "下拉框-车型数据加载成功！";
    }
    else
    {
        qWarning() << "下拉框-车型数据加载失败！";
    }

}

//信号槽绑定FaultTable1
void FaultTable::initSignalSlots()
{
    // 车型选中变化 → 联动刷新设备下拉框（核心新增信号）
    connect(ui->cboVehicle, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
            this, &FaultTable::onVehicleChanged);
    // 设备选中变化 + 搜索框变化 → 执行筛选
    connect(ui->cboEquipment, &QComboBox::currentTextChanged, this, &FaultTable::onComboBoxChanged);
    connect(ui->lineEdit, &QLineEdit::textChanged,this,&FaultTable::onComboBoxChanged);
}

//添加cboVehicle数据
bool FaultTable::loadVehicleData()
{
    // 前置校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[车型加载] 数据库未连接！";
        return false;
    }

    // 获取数据库连接（避免重复创建）
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);

    // 执行查询
    const QString sql = "SELECT DISTINCT vehicle_name FROM vehicle ORDER BY vehicle_name;";
    if (!query.exec(sql)) {
        qCritical() << "[车型加载] 查询失败：" << query.lastError().text();
        return false;
    }

    // 遍历结果（过滤空值）
    int loadCount = 0;
    while (query.next()) {
        const QString vehicleName = query.value("vehicle_name").toString().trimmed(); // 去除首尾空格
        if (!vehicleName.isEmpty()) {
            ui->cboVehicle->addItem(vehicleName, QVariant(vehicleName)); // 文本+用户数据（便于取值）
            loadCount++;
        }
    }

    // 空数据检测
    if (loadCount == 0) {
        qWarning() << "[车型加载] 车型表无有效数据！";
        return false;
    }

    qInfo() << "[车型加载] 成功加载" << loadCount << "条车型数据";
    return true;
}


//添加cboVehicle_2数据
bool FaultTable::loadVehicleData_2()
{
    // 前置校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[车型加载] 数据库未连接！";
        return false;
    }

    // 获取数据库连接（避免重复创建）
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);

    // 执行查询
    const QString sql = "SELECT DISTINCT vehicle_name FROM vehicle ORDER BY vehicle_name;";
    if (!query.exec(sql)) {
        qCritical() << "[车型加载] 查询失败：" << query.lastError().text();
        return false;
    }

    // 遍历结果（过滤空值）
    int loadCount = 0;
    while (query.next()) {
        const QString vehicleName = query.value("vehicle_name").toString().trimmed(); // 去除首尾空格
        if (!vehicleName.isEmpty()) {
            ui->cboVehicle_2->addItem(vehicleName, QVariant(vehicleName)); // 文本+用户数据（便于取值）
            loadCount++;
        }
    }

    // 空数据检测
    if (loadCount == 0) {
        qWarning() << "[车型加载] 车型表无有效数据！";
        return false;
    }

    qInfo() << "[车型加载] 成功加载" << loadCount << "条车型数据";
    return true;
}

void FaultTable::initSignalSlots_2()
{
    // 车型选中变化 → 联动刷新设备下拉框（核心新增信号）
    connect(ui->cboVehicle_2, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
            this, &FaultTable::onVehicleChanged_2);
    // 设备选中变化 + 搜索框变化 → 执行筛选
    connect(ui->cboEquipment_2, &QComboBox::currentTextChanged, this, &FaultTable::onComboBoxChanged_2);
    connect(ui->lineEdit_2, &QLineEdit::textChanged,this,&FaultTable::onComboBoxChanged_2);
}


//加载FaultTable1 cboEquipment
bool FaultTable::loadEquipmentData()
{
    // 前置校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[设备加载] 数据库未连接！";
        return false;
    }

    // 获取连接+执行查询
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    const QString sql = "SELECT DISTINCT equipment_name FROM fault_equipment ORDER BY equipment_name;";

    if (!query.exec(sql)) {
        qCritical() << "[设备加载] 查询失败：" << query.lastError().text();
        return false;
    }

    // 遍历结果
    int loadCount = 0;
    while (query.next()) {
        const QString equipName = query.value("equipment_name").toString().trimmed();
        if (!equipName.isEmpty()) {
            ui->cboEquipment->addItem(equipName, QVariant(equipName));
            loadCount++;
        }
    }

    // 空数据检测
    if (loadCount == 0) {
        qWarning() << "[设备加载] 故障设备表无有效数据！";
        return false;
    }

    qInfo() << "[设备加载] 成功加载" << loadCount << "条设备数据";
    return true;
}

//加载cboEquipment FaultTable1
bool FaultTable::loadEquipmentDataByVehicle(const QString &vehicleName)
{
    // 前置校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[联动加载设备] 数据库未连接！";
        return false;
    }
    QString vehicleNameTrim = vehicleName.trimmed();
    if (vehicleNameTrim.isEmpty()) {
        qWarning() << "[联动加载设备] 车型名称为空！";
        return false;
    }

    // 清空设备下拉框原有数据，只保留默认项【请选择设备】
    ui->cboEquipment->clear();
    ui->cboEquipment->addItem("请选择设备", QVariant(""));
    ui->cboEquipment->setEnabled(true); // 启用设备下拉框

    // 获取数据库连接+执行查询：【只查当前选中车型】关联的故障设备，精准匹配
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    // 关联查询：通过vehicle_name找到vehicle_id，再查询该ID下的所有设备
    const QString sql = R"(
                        SELECT DISTINCT fe.equipment_name
                        FROM fault_equipment fe
                        INNER JOIN vehicle v ON fe.vehicle_id = v.vehicle_id
                        WHERE v.vehicle_name = ?
                        ORDER BY fe.equipment_name
                        )";

    query.prepare(sql);
    query.bindValue(0, vehicleNameTrim);
    if (!query.exec()) {
        qCritical() << "[联动加载设备] 查询失败：" << query.lastError().text();
        return false;
    }

    // 遍历结果加载设备数据
    int loadCount = 0;
    while (query.next()) {
        const QString equipName = query.value("equipment_name").toString().trimmed();
        if (!equipName.isEmpty()) {
            ui->cboEquipment->addItem(equipName, QVariant(equipName));
            loadCount++;
        }
    }

    // 空数据检测：当前车型无关联设备
    if (loadCount == 0) {
        qWarning() << "[联动加载设备] 车型【" << vehicleNameTrim << "】暂无关联故障设备！";
        return false;
    }

    qInfo() << "[联动加载设备] 车型【" << vehicleNameTrim << "】成功加载" << loadCount << "条设备数据";
    return true;
}

bool FaultTable::loadEquipmentDataByVehicle_2(const QString &vehicleName)
{
    // 前置校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[联动加载设备] 数据库未连接！";
        return false;
    }
    QString vehicleNameTrim = vehicleName.trimmed();
    if (vehicleNameTrim.isEmpty()) {
        qWarning() << "[联动加载设备] 车型名称为空！";
        return false;
    }

    // 清空设备下拉框原有数据，只保留默认项【请选择设备】
    ui->cboEquipment_2->clear();
    ui->cboEquipment_2->addItem("请选择设备", QVariant(""));
    ui->cboEquipment_2->setEnabled(true); // 启用设备下拉框

    // 获取数据库连接+执行查询：【只查当前选中车型】关联的故障设备，精准匹配
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    // 关联查询：通过vehicle_name找到vehicle_id，再查询该ID下的所有设备，精准无错
    const QString sql = R"(
                        SELECT DISTINCT fe.equipment_name
                        FROM fault_equipment fe
                        INNER JOIN vehicle v ON fe.vehicle_id = v.vehicle_id
                        WHERE v.vehicle_name = ?
                        ORDER BY fe.equipment_name
                        )";

    query.prepare(sql);
    query.bindValue(0, vehicleNameTrim);
    if (!query.exec()) {
        qCritical() << "[联动加载设备] 查询失败：" << query.lastError().text();
        return false;
    }

    // 遍历结果加载设备数据
    int loadCount = 0;
    while (query.next()) {
        const QString equipName = query.value("equipment_name").toString().trimmed();
        if (!equipName.isEmpty()) {
            ui->cboEquipment_2->addItem(equipName, QVariant(equipName));
            loadCount++;
        }
    }

    // 空数据检测：当前车型无关联设备
    if (loadCount == 0) {
        qWarning() << "[联动加载设备] 车型【" << vehicleNameTrim << "】暂无关联故障设备！";
        return false;
    }

    qInfo() << "[联动加载设备] 车型【" << vehicleNameTrim << "】成功加载" << loadCount << "条设备数据";
    return true;
}


void FaultTable::onVehicleChanged(int index)
{
    // 索引0 = 请选择车型 → 清空设备框+禁用+重置筛选
    if(index == 0)
    {
        ui->cboEquipment->clear();
        ui->cboEquipment->addItem("请选择设备", QVariant(""));
        ui->cboEquipment->setEnabled(false);
        ui->lineEdit->clear();
        filterFaultData("", "", ""); // 加载全部数据
        return;
    }

    // 选中有效车型 → 加载该车型下的设备
    QString vehicleName = ui->cboVehicle->currentData().toString().trimmed();
    loadEquipmentDataByVehicle(vehicleName);

    // 联动筛选：选中车型后，自动筛选该车型的所有数据
    filterFaultData(vehicleName, "", "");
}


void FaultTable::onVehicleChanged_2(int index)
{
    // 索引0 = 请选择车型 → 清空设备框+禁用+重置筛选
    if(index == 0)
    {
        ui->cboEquipment_2->clear();
        ui->cboEquipment_2->addItem("请选择设备", QVariant(""));
        ui->cboEquipment_2->setEnabled(false);
        ui->lineEdit_2->clear();
        filterFaultData_2("", "", ""); // 加载全部数据
        return;
    }

    // 选中有效车型 → 加载该车型下的设备
    QString vehicleName = ui->cboVehicle_2->currentData().toString().trimmed();
    loadEquipmentDataByVehicle_2(vehicleName);

    // 联动筛选：选中车型后，自动筛选该车型的所有数据
    filterFaultData_2(vehicleName, "", "");
}

void FaultTable::filterFaultData(const QString &vehicle, const QString &equipment, const QString &faultPhenomenon)
{
    // 前置校验：数据库连接有效性校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[故障筛选] 数据库未连接！";
        return;
    }

    // 获取数据库连接 & 初始化查询对象
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    QList<QVariant> params;

    QString sql = R"(
                  SELECT
                  fep.part_id,
                  fep.part_name,
                  fe.fault_phenomenon,
                  fep.fault_reason,
                  fep.repair_suggest,
                  fep.fault_probability
                  FROM vehicle v
                  INNER JOIN fault_equipment fe ON v.vehicle_id = fe.vehicle_id
                  INNER JOIN fault_equipment_part fep ON fe.equipment_id = fep.equipment_id
                  WHERE 1=1
                  )";

    // 1. 拼接【车辆名称】筛选条件（参数化，防止SQL注入）
    if (!vehicle.isEmpty()) {
        sql += " AND v.vehicle_name = ?";
        params.append(vehicle);
    }

    // 2. 拼接【故障设备名称】筛选条件（参数化，防止SQL注入）
    if (!equipment.isEmpty()) {
        sql += " AND fe.equipment_name = ?";
        params.append(equipment);
    }
    //模糊查询
    if (!faultPhenomenon.isEmpty()) {
        sql += " AND fe.fault_phenomenon LIKE ?";
        params.append(QString("%%1%").arg(faultPhenomenon));
    }

    sql += " ORDER BY fep.fault_probability DESC ";

    // 绑定参数并执行查询
    query.prepare(sql);
    for (int i = 0; i < params.size(); ++i) {
        query.bindValue(i, params.at(i));
    }

    // 执行查询并捕获错误
    if (!query.exec()) {
        qCritical() << "[故障筛选] 查询失败：" << query.lastError().text();
        qCritical() << "[执行SQL] " << sql; // 调试用：打印执行的SQL语句
        return;
    }
    renderFaultTable(query);
}



void FaultTable::filterFaultData_2(const QString &vehicle, const QString &equipment, const QString &faultPhenomenon)
{
    // 前置校验：数据库连接有效性校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[故障筛选] 数据库未连接！";
        return;
    }

    // 获取数据库连接 & 初始化查询对象
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    QList<QVariant> params;

    QString sql = R"(
                  SELECT
                  fep.part_id,
                  fep.part_name,
                  fe.fault_phenomenon,
                  fep.fault_reason,
                  fep.repair_suggest,
                  fep.fault_probability
                  FROM vehicle v
                  INNER JOIN fault_equipment fe ON v.vehicle_id = fe.vehicle_id
                  INNER JOIN fault_equipment_part fep ON fe.equipment_id = fep.equipment_id
                  WHERE 1=1
                  )";

    // 1. 拼接【车辆名称】筛选条件（参数化，防止SQL注入）
    if (!vehicle.isEmpty()) {
        sql += " AND v.vehicle_name = ?";
        params.append(vehicle);
    }

    // 2. 拼接【故障设备名称】筛选条件（参数化，防止SQL注入）
    if (!equipment.isEmpty()) {
        sql += " AND fe.equipment_name = ?";
        params.append(equipment);
    }
    //模糊查询
    if (!faultPhenomenon.isEmpty()) {
        sql += " AND fe.fault_phenomenon LIKE ?";
        params.append(QString("%%1%").arg(faultPhenomenon));
    }

    sql += " ORDER BY fep.fault_probability DESC ";

    // 绑定参数并执行查询
    query.prepare(sql);
    for (int i = 0; i < params.size(); ++i) {
        query.bindValue(i, params.at(i));
    }

    // 执行查询并捕获错误
    if (!query.exec()) {
        qCritical() << "[故障筛选] 查询失败：" << query.lastError().text();
        qCritical() << "[执行SQL] " << sql; // 调试用：打印执行的SQL语句
        return;
    }
    renderFaultTable_2(query);
}


//刷新tableWidget1
void FaultTable::renderFaultTable(QSqlQuery &query)
{

    int rowCount = ui->tableWidget->rowCount();
    int colCount = ui->tableWidget->columnCount();
    for(int i = 0; i < rowCount; ++i)
    {
        for(int j = 0; j < colCount; ++j)
        {
            QTableWidgetItem *item = ui->tableWidget->item(i, j);
            if(item != nullptr)
            {
                delete item;  // 手动释放内存
                item = nullptr; // 置空指针，防止野指针
            }
        }
    }

    // 清空表格
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    int row = 0;
    //可能性列 固定索引
    //    const int possibilityColumn = 5;
    // 权重列 固定索引
    const int weightColumn = 6;

    //隐藏索引id
    const int partIdColumn =7;


    while (query.next()) {

        // 获取零件ID，存入变量
        QString partId = query.value("part_id").toString().trimmed();

        ui->tableWidget->insertRow(row);

        // 列0：序号（自定义，从1开始）
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
        // 列1：故障名称
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(query.value("part_name").toString().trimmed()));
        // 列2：故障现象
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(query.value("fault_phenomenon").toString().trimmed()));
        // 列3：故障原因
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(query.value("fault_reason").toString().trimmed()));
        // 列4：维修方法
        ui->tableWidget->setItem(row, 4, new QTableWidgetItem(query.value("repair_suggest").toString().trimmed()));
        //列5： 可能性
        ui->tableWidget->setItem(row,5,new QTableWidgetItem(query.value("fault_probability").toString().trimmed()));

        // 方案1：数据库无weight字段，填充默认值
        ui->tableWidget->setItem(row, weightColumn, new QTableWidgetItem("暂无数据"));

        //预留权重值
        // ui->tableWidget->setItem(row, weightColumn, new QTableWidgetItem(query.value("weight").toString()));


        ui->tableWidget->setItem(row, partIdColumn, new QTableWidgetItem(partId));


        for (int col = 0; col < ui->tableWidget->columnCount(); ++col) {
            QTableWidgetItem *item = ui->tableWidget->item(row, col);
            if(item != nullptr){
                item->setTextAlignment(Qt::AlignCenter);
            }
        }
        row++;
    }
    // 表格自适应列宽，优化显示效果
    ui->tableWidget->resizeColumnsToContents();
    ui->tableWidget->resizeRowsToContents();
    ui->tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

}


void FaultTable::renderFaultTable_2(QSqlQuery &query)
{
    // 清空表格
    ui->tableWidget_2->clearContents();
    ui->tableWidget_2->setRowCount(0);
    int row = 0;
    //可能性列 固定索引
    const int possibilityColumn = 5;
    // 权重列 固定索引
    const int weightColumn = 6;

    //隐藏索引id
    const int partIdColumn =7;

    // 隐藏零件ID列
    ui->tableWidget_2->setColumnHidden(partIdColumn, true);

    while (query.next()) {

        // 获取零件ID，存入变量
        QString partId = query.value("part_id").toString().trimmed();

        ui->tableWidget_2->insertRow(row);

        // 列0：序号（自定义，从1开始）
        ui->tableWidget_2->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
        // 列1：故障名称
        ui->tableWidget_2->setItem(row, 1, new QTableWidgetItem(query.value("part_name").toString().trimmed()));
        // 列2：故障现象
        ui->tableWidget_2->setItem(row, 2, new QTableWidgetItem(query.value("fault_phenomenon").toString().trimmed()));
        // 列3：故障原因
        ui->tableWidget_2->setItem(row, 3, new QTableWidgetItem(query.value("fault_reason").toString().trimmed()));
        // 列4：维修方法
        ui->tableWidget_2->setItem(row, 4, new QTableWidgetItem(query.value("repair_suggest").toString().trimmed()));

        bool convertOk = false;
        int possibilityValue = query.value("fault_probability").toInt(&convertOk);
        QPushButton *btnPossibility = new QPushButton();
        btnPossibility->setFlat(true);
        btnPossibility->setFocusPolicy(Qt::NoFocus);
        btnPossibility->setCursor(Qt::PointingHandCursor);


        btnPossibility->setFixedSize(90, 26);

        if (convertOk && possibilityValue >=0 && possibilityValue <=100) {
            btnPossibility->setText(QString::number(possibilityValue) + "%");
            if (possibilityValue >= 70) {
                // 高风险：红色系
                btnPossibility->setStyleSheet(R"(
                                              QPushButton{background:rgb(255, 102, 102);color:white;border:2px solid rgb(204,51,51);border-radius:4px;padding:0px;margin:0px;text-align:center;}
                                              QPushButton:pressed{background:rgb(220,80,80);border:2px solid rgb(150,30,30);}
                                              )");
            } else if (possibilityValue >= 30) {
                // 中风险：黄色系
                btnPossibility->setStyleSheet(R"(
                                              QPushButton{background:rgb(255, 230, 153);color:black;border:2px solid rgb(204,180,80);border-radius:4px;padding:0px;margin:0px;text-align:center;}
                                              QPushButton:pressed{background:rgb(220,200,120);border:2px solid rgb(180,150,50);}
                                              )");
            } else {
                // 低风险：绿色系
                btnPossibility->setStyleSheet(R"(
                                              QPushButton{background:rgb(153, 255, 153);color:black;border:2px solid rgb(80,204,80);border-radius:4px;padding:0px;margin:0px;text-align:center;}
                                              QPushButton:pressed{background:rgb(120,220,120);border:2px solid rgb(50,180,50);}
                                              )");
            }
        } else {
            // 异常值：灰色样式+提示文本
            btnPossibility->setText("无效值");
            btnPossibility->setStyleSheet(R"(
                                          QPushButton{background:rgb(220,220,220);color:black;border:2px solid rgb(180,180,180);border-radius:4px;padding:0px;margin:0px;text-align:center;}
                                          QPushButton:pressed{background:rgb(200,200,200);border:2px solid rgb(150,150,150);}
                                          )");
        }

        //控件居中+留白
        QWidget *cellWidget = new QWidget();
        QHBoxLayout *layout = new QHBoxLayout(cellWidget);
        layout->addWidget(btnPossibility);       // 把按钮放进布局
        layout->setAlignment(Qt::AlignCenter);   // 按钮在布局中水平+垂直居中
        layout->setContentsMargins(6,6,6,6);     // 给容器设置内边距
        layout->setSpacing(0);
        ui->tableWidget_2->setCellWidget(row, possibilityColumn, cellWidget); // 把容器放进单元格

        // 方案1：数据库无weight字段，填充默认值
        ui->tableWidget_2->setItem(row, weightColumn, new QTableWidgetItem("暂无数据"));

        ui->tableWidget_2->setItem(row, partIdColumn, new QTableWidgetItem(partId));

        for (int col = 0; col < ui->tableWidget_2->columnCount(); ++col) {
            //只对有item的列做居中
            if(col == possibilityColumn) continue;
            QTableWidgetItem *item = ui->tableWidget_2->item(row, col);
            if(item != nullptr){
                item->setTextAlignment(Qt::AlignCenter);
                // 设置单元格文字不换行
                //                item->setTextInteractionFlags(Qt::TextSelectableByMouse);
            }
        }
        row++;
    }
    // 表格自适应列宽，优化显示效果
    ui->tableWidget_2->resizeColumnsToContents();
    // 优化行高，适配按钮高度，无多余留白
    ui->tableWidget_2->verticalHeader()->setDefaultSectionSize(36);
    // 表格自适应列宽，优化显示效果
    ui->tableWidget_2->resizeRowsToContents();
    ui->tableWidget_2->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableWidget_2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}
bool FaultTable::addVehicle(const QString &vehicleName)
{
    // 1. 前置校验：数据库连接+非空判断
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[新增车型] 数据库未连接！";
        return false;
    }
    QString vehicleNameTrim = vehicleName.trimmed();
    if (vehicleNameTrim.isEmpty()) {
        qWarning() << "[新增车型] 车型名称不能为空！";
        return false;
    }

    // 2. 校验：该车型是否已存在（避免重复插入）
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    QString checkSql = "SELECT vehicle_name FROM vehicle WHERE vehicle_name = ?";
    query.prepare(checkSql);
    query.bindValue(0, vehicleNameTrim);
    if(query.exec() && query.next()){
        qWarning() << "[新增车型] 车型【" << vehicleNameTrim << "】已存在，无需重复添加！";
        return false;
    }

    // 3. 执行插入：生成32位ID + 参数化插入 防止SQL注入
    QString sql = "INSERT INTO vehicle (vehicle_id, vehicle_name) VALUES (?, ?)";
    query.prepare(sql);
    query.bindValue(0, generateUuid()); // 生成唯一主键ID
    query.bindValue(1, vehicleNameTrim);

    if (query.exec()) {
        qInfo() << "[新增车型] 车型【" << vehicleNameTrim << "】新增成功！";
        return true;
    } else {
        qCritical() << "[新增车型] 插入失败：" << query.lastError().text();
        return false;
    }
}

bool FaultTable::addEquipment(const QString &vehicleName, const QString &equipmentName, const QString &faultPhenomenon)
{
    // 1. 前置校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[新增设备] 数据库未连接！";
        return false;
    }
    QString equipNameTrim = equipmentName.trimmed();
    QString faultPheTrim = faultPhenomenon.trimmed();
    QString vehicleNameTrim = vehicleName.trimmed();
    if (equipNameTrim.isEmpty()) {
        qWarning() << "[新增设备] 设备名称不能为空！";
        return false;
    }
    if (faultPheTrim.isEmpty()) {
        qWarning() << "[新增设备] 故障现象不能为空！";
        return false;
    }
    if (vehicleNameTrim.isEmpty()) {
        qWarning() << "[新增设备] 请先选择归属车型！";
        return false;
    }

    // 2. 先查询：获取该车型对应的vehicle_id（外键关联核心）
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    QString getVehicleIdSql = "SELECT vehicle_id FROM vehicle WHERE vehicle_name = ?";
    query.prepare(getVehicleIdSql);
    query.bindValue(0, vehicleNameTrim);
    QString vehicleId;
    if(!query.exec() || !query.next()){
        qCritical() << "[新增设备] 车型【" << vehicleNameTrim << "】不存在，请先新增车型！";
        return false;
    } else {
        vehicleId = query.value("vehicle_id").toString();
    }

    // 3. 校验：该车型下是否已存在该设备（避免重复）
    QString checkSql = "SELECT equipment_name FROM fault_equipment WHERE vehicle_id = ? AND equipment_name = ?";
    query.prepare(checkSql);
    query.bindValue(0, vehicleId);
    query.bindValue(1, equipNameTrim);
    if(query.exec() && query.next()){
        qWarning() << "[新增设备] 车型【" << vehicleNameTrim << "】下的设备【" << equipNameTrim << "】已存在！";
        return false;
    }

    // 4. 执行插入：生成32位设备ID + 参数化插入
    QString sql = "INSERT INTO fault_equipment (equipment_id, equipment_name, vehicle_id, fault_phenomenon) VALUES (?, ?, ?, ?)";
    query.prepare(sql);
    query.bindValue(0, generateUuid()); // 生成唯一设备主键ID
    query.bindValue(1, equipNameTrim);
    query.bindValue(2, vehicleId);
    query.bindValue(3, faultPheTrim);

    if (query.exec()) {
        qInfo() << "[新增设备] 设备【" << equipNameTrim << "】新增成功，归属车型：" << vehicleNameTrim;
        return true;
    } else {
        qCritical() << "[新增设备] 插入失败：" << query.lastError().text();
        return false;
    }
}

QString FaultTable::generateUuid()
{
    QUuid uuid = QUuid::createUuid();
    QString uuidStr = uuid.toString().remove("{").remove("}").remove("-");
    return uuidStr.left(32); // 确保是32位，完全匹配建表的VARCHAR(32)
}

bool FaultTable::addFaultPart(const QString &vehicleName, const QString &equipmentName, const QString &partName, const QString &faultReason, const QString &repairSuggest, int faultProbability)
{
    // 1. 前置校验
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[新增零件] 数据库未连接！";
        return false;
    }

    // 非空校验
    if (vehicleName.isEmpty() || equipmentName.isEmpty() || partName.isEmpty()) {
        qWarning() << "[新增零件] 车型、设备、零件名称不能为空！";
        return false;
    }

    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);

    // 2. 关键步骤：根据 车型名 + 设备名 查询对应的 equipment_id
    // 因为零件表需要 equipment_id 作为外键
    QString getEquipIdSql = R"(
                            SELECT fe.equipment_id
                            FROM fault_equipment fe
                            INNER JOIN vehicle v ON fe.vehicle_id = v.vehicle_id
                            WHERE v.vehicle_name = ? AND fe.equipment_name = ?
                            )";
    query.prepare(getEquipIdSql);
    query.bindValue(0, vehicleName);
    query.bindValue(1, equipmentName);

    if (!query.exec() || !query.next()) {
        qCritical() << "[新增零件] 未找到该设备对应的ID，可能是车型或设备名错误。";
        return false;
    }

    QString equipmentId = query.value("equipment_id").toString();

    // 3. 校验：该设备下是否已存在同名零件（可选，防止重复）
    QString checkSql = "SELECT part_name FROM fault_equipment_part WHERE equipment_id = ? AND part_name = ?";
    query.prepare(checkSql);
    query.bindValue(0, equipmentId);
    query.bindValue(1, partName);
    if (query.exec() && query.next()) {
        qWarning() << "[新增零件] 该设备下已存在同名零件：" << partName;
        return false;
    }

    // 4. 执行插入
    QString insertSql = R"(
                        INSERT INTO fault_equipment_part
                        (part_id, part_name, equipment_id, fault_reason, repair_suggest, fault_probability)
                        VALUES (?, ?, ?, ?, ?, ?)
                        )";

    query.prepare(insertSql);
    query.bindValue(0, generateUuid());       // 生成32位ID
    query.bindValue(1, partName);             // 零件名称
    query.bindValue(2, equipmentId);          // 关键：上面查到的外键ID
    query.bindValue(3, faultReason);          // 故障原因
    query.bindValue(4, repairSuggest);        // 维修建议
    query.bindValue(5, faultProbability);     // 故障概率

    if (query.exec()) {
        qInfo() << "[新增零件] 成功：" << partName;
        return true;
    } else {
        qCritical() << "[新增零件] 失败：" << query.lastError().text();
        return false;
    }
}

bool FaultTable::deleteFaultPart(const QString &partId)
{
    // 1. 前置校验：数据库连接+非空判断
    if (!m_dbInstance || !m_dbInstance->openConnection()) {
        qCritical() << "[删除零件] 数据库未连接！";
        return false;
    }
    if (partId.isEmpty()) {
        qWarning() << "[删除零件] 零件ID为空，删除失败！";
        return false;
    }

    // 2. 获取数据库连接，执行参数化删除
    QSqlDatabase db = QSqlDatabase::database(m_dbInstance->getConnName());
    QSqlQuery query(db);
    QString delSql = "DELETE FROM fault_equipment_part WHERE part_id = ?";
    query.prepare(delSql);
    query.bindValue(0, partId); // 用主键part_id删除

    if (query.exec()) {
        if(query.numRowsAffected() > 0){
            qInfo() << "[删除零件] 零件ID：" << partId << " 删除成功！";
            return true;
        }else{
            qWarning() << "[删除零件] 该零件数据不存在，无需删除！";
            return false;
        }
    } else {
        qCritical() << "[删除零件] 删除失败：" << query.lastError().text();
        return false;
    }
}

void FaultTable::onComboBoxChanged()
{
    // 关键：先判断下拉框索引，索引0是默认提示项，直接传空值
    QString vehicle = "";
    if(ui->cboVehicle->currentIndex() > 0)
    {
        vehicle = ui->cboVehicle->currentData().toString().trimmed();
    }

    QString equipment = "";
    if(ui->cboEquipment->currentIndex() > 0)
    {
        equipment = ui->cboEquipment->currentData().toString().trimmed();
    }

    const QString faultPhenomenon  = ui->lineEdit->text().trimmed();
    filterFaultData(vehicle, equipment,faultPhenomenon);
}


void FaultTable::onComboBoxChanged_2()
{
    // 关键：先判断下拉框索引，索引0是默认提示项，直接传空值
    QString vehicle = "";
    if(ui->cboVehicle_2->currentIndex() > 0)
    {
        vehicle = ui->cboVehicle_2->currentData().toString().trimmed();
    }

    QString equipment = "";
    if(ui->cboEquipment_2->currentIndex() > 0)
    {
        equipment = ui->cboEquipment_2->currentData().toString().trimmed();
    }

    const QString faultPhenomenon  = ui->lineEdit_2->text().trimmed();
    filterFaultData_2(vehicle, equipment,faultPhenomenon);
}

void FaultTable::on_commitbutton_clicked()
{
    // 1. 获取界面输入的内容 (替换成你的输入框控件名！！！)
    QString vehicleName = ui->leVehicleName->text();    // leVehicleName = 车型输入框
    QString equipmentName = ui->leEquipmentName->text();// leEquipmentName = 设备输入框
    QString faultPhenomenon = ui->leFaultPhenomenon->text();// leFaultPhenomenon = 故障现象输入框

    // 2. 执行新增逻辑：先新增车型 → 再新增设备
    bool isVehicleOk = addVehicle(vehicleName);
    // 即使车型已存在，也继续新增设备（兼容：给已有车型加新设备）
    bool isEquipOk = addEquipment(vehicleName, equipmentName, faultPhenomenon);

    // 3. 新增成功后：自动刷新下拉框+清空输入框，体验优化
    if (isVehicleOk || isEquipOk) {
        initComboBoxData(); // 刷新车型/设备下拉框，新增的数据立刻显示
        initComboBoxData2();
        ui->leVehicleName->clear();
        ui->leEquipmentName->clear();
        ui->leFaultPhenomenon->clear();
        // 弹窗提示成功
        QMessageBox::information(this, "新增成功", "车型/设备新增完成！下拉框已自动刷新~");
    } else {
        QMessageBox::warning(this, "新增失败", "车型/设备新增失败，请检查输入内容或日志！");
    }
}

void FaultTable::on_pushButton_clicked()
{
    // 1. 获取界面数据
    QString vehicle = ui->cboVehicle->currentText();
    QString equipment = ui->cboEquipment->currentText();
    QString partName = ui->lePartName->text().trimmed();
    QString faultReason = ui->leFaultReason->text().trimmed();
    QString repairSuggest = ui->leRepairSuggest->text().trimmed();

    // 2. 处理概率输入（转换为整数）
    bool ok;
    int probability = ui->leProbability->text().toInt(&ok);
    if (!ok || probability < 0 || probability > 100) {
        QMessageBox::warning(this, "输入错误", "故障概率必须是 0 到 100 之间的整数！");
        return;
    }

    // 3. 校验是否选择了车型和设备
    if (vehicle == "请选择车型") {
        QMessageBox::warning(this, "提示", "请先选择车型！");
        return;
    }
    if (equipment == "请选择设备") {
        QMessageBox::warning(this, "提示", "请先选择设备！");
        return;
    }

    // 4. 调用插入函数
    bool success = addFaultPart(vehicle, equipment, partName, faultReason, repairSuggest, probability);

    if (success) {
        QMessageBox::information(this, "成功", "故障零件数据保存成功！");

        // 5. 成功后刷新表格，让用户立刻看到新数据
        filterFaultData(vehicle, equipment, ""); // 刷新当前筛选条件下的表格

        // 6. 清空输入框
        ui->lePartName->clear();
        ui->leFaultReason->clear();
        ui->leRepairSuggest->clear();
        ui->leProbability->clear();
    } else {
        QMessageBox::critical(this, "失败", "数据保存失败，请查看日志。");
    }
}

bool FaultTable::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->groupBox || watched == ui->groupBox_2 || watched == ui->groupBox_3)
    {
        if (event->type() == QEvent::Enter)
        {
            QGroupBox *curGroup = qobject_cast<QGroupBox*>(watched);
            curGroup->setMinimumHeight(0);
            curGroup->setMaximumHeight(16777215);
            curGroup->layout()->activate();
        }
        else if (event->type() == QEvent::Leave)
        {
            QGroupBox *curGroup = qobject_cast<QGroupBox*>(watched);
            curGroup->setMinimumHeight(25);
            curGroup->setMaximumHeight(25);
        }
    }

    return QWidget::eventFilter(watched, event);
}
bool FaultTable::event(QEvent *event)
{
    if (event->type() != QEvent::ContextMenu)
    {
        return QWidget::event(event);
    }

    QContextMenuEvent *menuEvent = dynamic_cast<QContextMenuEvent*>(event);
    if(nullptr == menuEvent)
    {
        return QWidget::event(event);
    }

    QPoint tableLocalPoint = ui->tableWidget->viewport()->mapFromGlobal(menuEvent->globalPos());

    QModelIndex table1Index = ui->tableWidget->indexAt(tableLocalPoint);

    m_currentPartId = "";
    if (table1Index.isValid())
    {
        int curRow = table1Index.row();
        const int partIdColumn =7;
        QTableWidgetItem *idItem = ui->tableWidget->item(curRow, partIdColumn);
        if(idItem != nullptr) m_currentPartId = idItem->text().trimmed();

        ui->tableWidget->setCurrentIndex(table1Index);
        m_tableRightMenu->clear();
        m_tableRightMenu->addAction(m_deleteAction);
        m_tableRightMenu->exec(menuEvent->globalPos());
        return true;
    }

    return QWidget::event(event);
}

void FaultTable::onTableWidgetDeleteFault()
{
    // 直接用缓存的partId，无行号、无索引
    if(m_currentPartId.isEmpty())
    {
        QMessageBox::warning(this, "删除失败", "未获取到有效的故障零件ID，无法删除！");
        return;
    }

    int ret = QMessageBox::question(this, "确认删除",
                                    QString("是否确定删除该故障数据？\n零件ID：%1").arg(m_currentPartId),
                                    QMessageBox::Yes | QMessageBox::No);
    if(ret != QMessageBox::Yes) return;

    bool delOk = deleteFaultPart(m_currentPartId);
    if(delOk)
    {
        QMessageBox::information(this, "删除成功", "故障数据删除完成！");
        onComboBoxChanged();
        ui->tableWidget->clearSelection();
    }
    else
    {
        QMessageBox::critical(this, "删除失败", "故障数据删除失败，请查看日志！");
    }
    m_currentPartId = ""; //删除后清空缓存
}
