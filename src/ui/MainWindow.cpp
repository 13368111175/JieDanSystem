#include "MainWindow.h"
#include "EditInfoDialog.h"
#include "EditDetailDialog.h"
#include "StatisticsDialog.h"
#include "CannedMsgDialog.h"
#include "FailRecordDialog.h"
#include "ManualBarcodeDialog.h"
#include "SearchCustomerDialog.h"
#include "VoiceSettingDialog.h"
#include "TimeSettingDialog.h"

#include "common/GlobalVars.h"
#include "common/ConfigManager.h"
#include "common/Database.h"
#include "common/NetworkQuery.h"
#include "common/CommonFunctions.h"
#include "common/DetailHelper.h"
#include "common/DataModels.h"

#include "ElaPushButton.h"
#include "ElaToolButton.h"
#include "ElaMenu.h"
#include "ElaText.h"
#include "ElaMessageBar.h"
#include "ElaContentDialog.h"
#include "ElaDef.h"

#include <QTableWidget>
#include <QTextEdit>
#include <QSplitter>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QKeyEvent>
#include <QCloseEvent>
#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>
#include <QApplication>
#include <QDateTime>
#include <QUuid>
#include <QtConcurrent>
#include <QStatusBar>
#include <algorithm>

#ifdef HAS_QXLSX
#include <xlsxdocument.h>
#endif

MainWindow *MainWindow::s_self = nullptr;

MainWindow *MainWindow::self()
{
    return s_self;
}

MainWindow::MainWindow(QWidget *parent)
    : ElaWindow(parent)
{
    s_self = this;
    initUI();
    initConnections();
    loadSettings();

    // 初始化数据库
    Database::instance().init();

    // 设置日志输出控件
    CommonFunctions::setLogWidget(m_logEdit);

    // 加载全局设置
    GlobalVars::播放语速 = ConfigManager::instance().readInt("voiceRate", 4);
    GlobalVars::恢复对话 = ConfigManager::instance().readBool("restoreChat", false);
    GlobalVars::搜寻等待 = ConfigManager::instance().readInt("searchWait", 3000);
    GlobalVars::判断等待 = ConfigManager::instance().readInt("judgeWait", 3000);
    GlobalVars::默认等待 = ConfigManager::instance().readInt("defaultWait", 3000);
}

MainWindow::~MainWindow()
{
    if (s_self == this)
        s_self = nullptr;
}

// ========================= UI 初始化 =========================

void MainWindow::initUI()
{
    setWindowTitle(QStringLiteral("结单系统"));
    resize(1100, 800);
    // ElaWindow 配置: 紧凑导航模式, 隐藏导航栏
    setNavigationBarDisplayMode(ElaNavigationType::Compact);
    moveToCenter();

    // 创建中心页面
    m_centralPage = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(m_centralPage);
    mainLayout->setContentsMargins(4, 4, 4, 4);
    mainLayout->setSpacing(4);

    // 工具栏
    initToolBar();
    auto *toolBar = new QWidget(m_centralPage);
    auto *tbLayout = new QHBoxLayout(toolBar);
    tbLayout->setContentsMargins(4, 2, 4, 2);
    tbLayout->setSpacing(6);

    // 登入下拉
    auto *loginBtn = new ElaToolButton(toolBar);
    loginBtn->setText(QStringLiteral("登入"));
    loginBtn->setPopupMode(QToolButton::InstantPopup);
    m_loginMenu = new ElaMenu(loginBtn);
    m_loginMenu->addAction(QStringLiteral("台湾虾皮"));
    m_loginMenu->addAction(QStringLiteral("大陆虾皮"));
    m_loginMenu->addAction(QStringLiteral("台湾卖货便"));
    m_loginMenu->addAction(QStringLiteral("Line官方号"));
    loginBtn->setMenu(m_loginMenu);

    // 功能按钮
    m_sendBtn = new ElaPushButton(QStringLiteral("发送"), toolBar);
    m_pauseBtn = new ElaPushButton(QStringLiteral("暂停"), toolBar);
    m_stopBtn = new ElaPushButton(QStringLiteral("停止"), toolBar);

    // 菜单下拉
    auto *menuBtn = new ElaToolButton(toolBar);
    menuBtn->setText(QStringLiteral("菜单"));
    menuBtn->setPopupMode(QToolButton::InstantPopup);
    m_actionMenu = new ElaMenu(menuBtn);
    m_actionMenu->addAction(QStringLiteral("统计分类"), this, &MainWindow::onStatistics);
    m_actionMenu->addAction(QStringLiteral("清空数据"), this, &MainWindow::onClearData);
    m_actionMenu->addAction(QStringLiteral("导入数据"), this, &MainWindow::onImportData);
    m_actionMenu->addAction(QStringLiteral("导出数据"), this, &MainWindow::onExportData);
    m_actionMenu->addAction(QStringLiteral("失败记录"), this, &MainWindow::onFailRecords);
    m_actionMenu->addAction(QStringLiteral("重算金额"), this, &MainWindow::onRecalculate);
    m_actionMenu->addAction(QStringLiteral("语音提示"), this, &MainWindow::onVoiceSetting);
    m_actionMenu->addAction(QStringLiteral("搜寻客人"), this, &MainWindow::onSearchCustomer);
    m_actionMenu->addAction(QStringLiteral("时间设置"), this, &MainWindow::onTimeSetting);
    m_actionMenu->addAction(QStringLiteral("手工条码"), this, &MainWindow::onManualBarcode);
    m_actionMenu->addAction(QStringLiteral("手工新增"), this, &MainWindow::onManualAdd);
    m_actionMenu->addAction(QStringLiteral("编码排序"), this, &MainWindow::onCodeSort);
    m_actionMenu->addAction(QStringLiteral("开启排序"), this, &MainWindow::onEnableSort);
    menuBtn->setMenu(m_actionMenu);

    // 其它下拉
    auto *otherBtn = new ElaToolButton(toolBar);
    otherBtn->setText(QStringLiteral("其它"));
    otherBtn->setPopupMode(QToolButton::InstantPopup);
    m_otherMenu = new ElaMenu(otherBtn);
    m_otherMenu->addAction(QStringLiteral("功能测试"));
    otherBtn->setMenu(m_otherMenu);

    // 加载缓存
    m_loadCacheBtn = new ElaPushButton(QStringLiteral("加载缓存"), toolBar);

    tbLayout->addWidget(loginBtn);
    tbLayout->addWidget(m_sendBtn);
    tbLayout->addWidget(m_pauseBtn);
    tbLayout->addWidget(m_stopBtn);
    tbLayout->addWidget(menuBtn);
    tbLayout->addWidget(otherBtn);
    tbLayout->addWidget(m_loadCacheBtn);
    tbLayout->addStretch();

    mainLayout->addWidget(toolBar);

    // 分割器: 上方表格 + 下方日志
    m_splitter = new QSplitter(Qt::Vertical, m_centralPage);

    initTable();
    m_splitter->addWidget(m_table);

    m_logEdit = new QTextEdit(m_centralPage);
    m_logEdit->setReadOnly(true);
    m_splitter->addWidget(m_logEdit);

    m_splitter->setStretchFactor(0, 3);
    m_splitter->setStretchFactor(1, 1);
    mainLayout->addWidget(m_splitter, 1);

    // 状态栏区域
    auto *statusBar = new QWidget(m_centralPage);
    auto *stLayout = new QHBoxLayout(statusBar);
    stLayout->setContentsMargins(8, 2, 8, 2);
    m_totalQtyLabel = new QLabel(QStringLiteral("商品数量:0"), statusBar);
    m_totalAmtLabel = new QLabel(QStringLiteral("商品金额:0"), statusBar);
    stLayout->addWidget(m_totalQtyLabel);
    stLayout->addSpacing(40);
    stLayout->addWidget(m_totalAmtLabel);
    stLayout->addStretch();
    mainLayout->addWidget(statusBar);

    // 表格右键菜单
    m_tableContextMenu = new ElaMenu(m_table);
    m_tableContextMenu->addAction(QStringLiteral("明细"), this, &MainWindow::onShowDetail);
    m_tableContextMenu->addAction(QStringLiteral("删除"), this, &MainWindow::onDeleteItem);
    m_table->setContextMenuPolicy(Qt::CustomContextMenu);

    // 日志右键菜单
    m_logContextMenu = new ElaMenu(m_logEdit);
    m_logContextMenu->addAction(QStringLiteral("清空"), this, &MainWindow::onClearLog);
    m_logEdit->setContextMenuPolicy(Qt::CustomContextMenu);

    // 添加到 ElaWindow 导航
    addPageNode(QStringLiteral("主页"), m_centralPage, ElaIconType::House);
}

void MainWindow::initToolBar()
{
    // 工具栏按钮在 initUI 中创建
}

void MainWindow::initTable()
{
    m_table = new QTableWidget(0, 9, m_centralPage);
    QStringList headers = {
        QStringLiteral("序號"), QStringLiteral("帳號"), QStringLiteral("編碼"),
        QStringLiteral("喊單"), QStringLiteral("日期"), QStringLiteral("品名"),
        QStringLiteral("數量"), QStringLiteral("金額"), QStringLiteral("主播")};
    m_table->setHorizontalHeaderLabels(headers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->setVisible(false);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setSortingEnabled(false);
}

void MainWindow::initConnections()
{
    // 工具栏按钮
    connect(m_sendBtn, &ElaPushButton::clicked, this, &MainWindow::onSendClicked);
    connect(m_pauseBtn, &ElaPushButton::clicked, this, &MainWindow::onPauseClicked);
    connect(m_stopBtn, &ElaPushButton::clicked, this, &MainWindow::onStopClicked);
    connect(m_loadCacheBtn, &ElaPushButton::clicked, this, &MainWindow::onLoadCacheClicked);

    // 表格双击
    connect(m_table, &QTableWidget::cellDoubleClicked,
            this, &MainWindow::onTableDoubleClicked);

    // 右键菜单
    connect(m_table, &QWidget::customContextMenuRequested, [this](const QPoint &pos)
            {
        if (m_table->currentRow() >= 0)
            m_tableContextMenu->popup(m_table->viewport()->mapToGlobal(pos)); });
    connect(m_logEdit, &QWidget::customContextMenuRequested, [this](const QPoint &pos)
            { m_logContextMenu->popup(m_logEdit->mapToGlobal(pos)); });

    // 列头排序
    connect(m_table->horizontalHeader(), &QHeaderView::sectionClicked,
            this, &MainWindow::onHeaderClicked);
}

void MainWindow::loadSettings()
{
    // 恢复列宽
    QList<int> widths = ConfigManager::instance().readIntArray("colWidths",
                                                               {75, 140, 75, 130, 80, 75, 75, 75, 75});
    for (int i = 0; i < qMin(widths.size(), m_table->columnCount()); ++i)
    {
        m_table->setColumnWidth(i, widths[i]);
    }
}

void MainWindow::saveColumnWidths()
{
    QList<int> widths;
    for (int i = 0; i < m_table->columnCount(); ++i)
        widths << m_table->columnWidth(i);
    ConfigManager::instance().saveIntArray("colWidths", widths);
}

// ========================= 键盘事件 (条码扫描) =========================

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter)
    {
        processBarcode(m_barcodeBuffer);
        m_barcodeBuffer.clear();
    }
    else
    {
        QString text = event->text();
        if (!text.isEmpty())
        {
            m_barcodeBuffer += text;
        }
    }
    ElaWindow::keyPressEvent(event);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    saveColumnWidths();
    QApplication::quit();
    ElaWindow::closeEvent(event);
}

// ========================= 条码处理 =========================

QString MainWindow::processBarcode(const QString &barcode)
{
    QString code = barcode.trimmed();
    if (code.isEmpty())
        return QStringLiteral("条码为空");

    if (m_barcodeSet.contains(code))
    {
        CommonFunctions::speak(QStringLiteral("条码重复"));
        return QStringLiteral("条码重复");
    }

    // 查询服务器
    auto *result = NetworkQuery::instance().queryBarcode(code);
    QString mess = result ? result->mess.trimmed() : QString();
    if (!result || mess.isEmpty())
    {
        CommonFunctions::speak(QStringLiteral("查询不到"));
        CommonFunctions::printLog(QStringLiteral("查询不到此条码:") + code);
        delete result;
        return QStringLiteral("查询不到");
    }

    int qty = CommonFunctions::extractQuantity(mess);
    int amt = CommonFunctions::extractAmount(mess);
    QString dateStr = extractDate(code);

    int rowNum = m_table->rowCount() + 1;
    int newRow = 0;
    m_table->insertRow(newRow);

    auto setCell = [&](int col, const QString &text)
    {
        m_table->setItem(newRow, col, new QTableWidgetItem(text));
    };

    setCell(0, QString::number(rowNum));
    setCell(1, result->user);
    setCell(2, result->nume);
    setCell(3, mess);
    setCell(4, dateStr);
    setCell(5, result->name);
    setCell(6, QString::number(qty));
    setCell(7, QString::number(amt));
    setCell(8, result->crea);

    // 存储条码信息到 UserRole
    QVariantMap tag;
    tag["barcode"] = code;
    tag["qty"] = qty;
    tag["amt"] = static_cast<float>(amt);
    m_table->item(newRow, 0)->setData(Qt::UserRole, tag);

    m_barcodeSet.insert(code);

    // 写入缓存
    ScanCache cache;
    cache.条码 = code;
    cache.客人 = result->user;
    cache.编码 = result->nume;
    cache.喊单 = mess;
    cache.日期 = dateStr;
    cache.品名 = result->name;
    cache.数量 = qty;
    cache.金额 = amt;
    cache.主播 = result->crea;
    Database::instance().writeScanCache(cache);

    delete result;

    CommonFunctions::speak(QString::number(amt));
    updateTotals();
    return QStringLiteral("成功");
}

QString MainWindow::extractDate(const QString &barcode)
{
    if (barcode.isEmpty())
        return barcode;
    if (barcode.length() >= 16)
        return barcode.mid(2, 4);
    return barcode.length() >= 4 ? barcode.left(4) : barcode;
}

// ========================= 合计更新 =========================

void MainWindow::updateTotals()
{
    float totalAmt = 0;
    int totalQty = 0;
    for (int r = 0; r < m_table->rowCount(); ++r)
    {
        auto *item = m_table->item(r, 0);
        if (!item)
            continue;
        QVariantMap tag = item->data(Qt::UserRole).toMap();
        totalAmt += tag.value("amt").toFloat();
        totalQty += tag.value("qty").toInt();
    }
    m_totalAmtLabel->setText(QStringLiteral("商品金额:%1").arg(totalAmt));
    m_totalQtyLabel->setText(QStringLiteral("商品数量:%1").arg(totalQty));
}

void MainWindow::renumberRows()
{
    int total = m_table->rowCount();
    for (int i = 0; i < total; ++i)
    {
        int displayIdx = total - i;
        auto *item = m_table->item(i, 0);
        if (item)
            item->setText(QString::number(displayIdx));
    }
}

// ========================= 工具栏操作 =========================

void MainWindow::onSendClicked()
{
    // 获取客人列表
    QSet<QString> customerSet;
    for (int r = 0; r < m_table->rowCount(); ++r)
    {
        auto *item = m_table->item(r, 1);
        if (item)
            customerSet.insert(item->text().toLower());
    }
    QStringList customers = customerSet.values();
    std::sort(customers.begin(), customers.end());

    if (customers.isEmpty())
    {
        QMessageBox::information(this, QString(), QStringLiteral("没有数据"));
        return;
    }

    CannedMsgDialog dlg(customers, this);
    if (dlg.exec() == QDialog::Accepted)
    {
        if (GlobalVars::正在发送.loadRelaxed() == 1)
        {
            CommonFunctions::printLog(QStringLiteral("重复发送"));
            return;
        }

        QString cannedMsg = dlg.cannedMessage();
        QString linkKey = dlg.linkKeyword();
        QStringList targets = dlg.customerList();

        auto details = DetailHelper::getOrderDetails(m_table, targets);
        GlobalVars::暂停发送 = false;
        GlobalVars::发送时间 = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
        m_pauseBtn->setText(QStringLiteral("暂停"));

        // 对单逻辑 (预留 - 需要集成 WebEngine 页面自动化)
        CommonFunctions::printLog(QStringLiteral("发送功能需要连接聊聊页面"));
        CommonFunctions::printLog(QStringLiteral("罐头信息: ") + cannedMsg);
        CommonFunctions::printLog(QStringLiteral("链接关键: ") + linkKey);
        CommonFunctions::printLog(QStringLiteral("待发送客人数: %1").arg(targets.size()));
    }
}

void MainWindow::onPauseClicked()
{
    if (GlobalVars::正在发送.loadRelaxed() != 1)
    {
        GlobalVars::暂停发送 = false;
        m_pauseBtn->setText(QStringLiteral("暂停"));
        return;
    }
    GlobalVars::暂停发送 = !GlobalVars::暂停发送;
    m_pauseBtn->setText(GlobalVars::暂停发送 ? QStringLiteral("继续") : QStringLiteral("暂停"));
    CommonFunctions::printLog(GlobalVars::暂停发送 ? QStringLiteral("已暂停发送") : QStringLiteral("继续发送"));
}

void MainWindow::onStopClicked()
{
    GlobalVars::正在发送.storeRelaxed(0);
    CommonFunctions::printLog(QStringLiteral("已停止发送"));
}

void MainWindow::onLoadCacheClicked()
{
    loadScanCache();
}

void MainWindow::loadScanCache()
{
    auto cacheList = Database::instance().readScanCache();
    if (cacheList.isEmpty())
        return;

    m_table->setRowCount(0);
    m_barcodeSet.clear();

    for (const auto &row : cacheList)
    {
        int r = 0;
        m_table->insertRow(r);

        auto setCell = [&](int col, const QString &text)
        {
            m_table->setItem(r, col, new QTableWidgetItem(text));
        };

        setCell(0, "0");
        setCell(1, row.客人);
        setCell(2, row.编码);
        setCell(3, row.喊单);
        setCell(4, row.日期);
        setCell(5, row.品名);
        setCell(6, QString::number(row.数量));
        setCell(7, QString::number(row.金额));
        setCell(8, row.主播);

        QVariantMap tag;
        tag["barcode"] = row.条码;
        tag["qty"] = row.数量;
        tag["amt"] = row.金额;
        m_table->item(r, 0)->setData(Qt::UserRole, tag);

        if (!row.条码.trimmed().isEmpty())
            m_barcodeSet.insert(row.条码);
    }

    renumberRows();
    updateTotals();
}

// ========================= 菜单操作 =========================

void MainWindow::onStatistics()
{
    StatisticsDialog dlg(m_table, this);
    dlg.exec();
}

void MainWindow::onClearData()
{
    if (QMessageBox::question(this, QStringLiteral("确认清空"),
                              QStringLiteral("要清空所有数据吗？")) != QMessageBox::Yes)
        return;

    m_table->setRowCount(0);
    m_barcodeSet.clear();
    Database::instance().clearScanCache();
    updateTotals();
}

void MainWindow::onImportData()
{
    QStringList files = QFileDialog::getOpenFileNames(this,
                                                      QStringLiteral("导入 Excel"), QString(), QStringLiteral("Excel (*.xlsx);;CSV (*.csv)"));
    if (files.isEmpty())
        return;

#ifdef HAS_QXLSX
    for (const QString &file : files)
    {
        QXlsx::Document xlsx(file);
        if (!xlsx.load())
        {
            QMessageBox::warning(this, QString(), QStringLiteral("加载失败: ") + file);
            continue;
        }
        int rowCount = xlsx.dimension().lastRow();
        // 假设第一行是表头
        for (int r = 2; r <= rowCount; ++r)
        {
            QString 帐号 = xlsx.read(r, 1).toString();
            QString 编码 = xlsx.read(r, 2).toString();
            QString 喊单 = xlsx.read(r, 3).toString();
            QString 日期 = xlsx.read(r, 4).toString();
            QString 品名 = xlsx.read(r, 5).toString();
            int 数量 = xlsx.read(r, 6).toInt();
            double 金额 = xlsx.read(r, 7).toDouble();

            int newRow = 0;
            m_table->insertRow(newRow);
            auto setCell = [&](int col, const QString &text)
            {
                m_table->setItem(newRow, col, new QTableWidgetItem(text));
            };
            setCell(0, QString::number(m_table->rowCount()));
            setCell(1, 帐号);
            setCell(2, 编码);
            setCell(3, 喊单);
            setCell(4, 日期);
            setCell(5, 品名);
            setCell(6, QString::number(数量));
            setCell(7, QString::number(金额));
            setCell(8, QString());

            QVariantMap tag;
            tag["barcode"] = QString();
            tag["qty"] = 数量;
            tag["amt"] = static_cast<float>(金额);
            m_table->item(newRow, 0)->setData(Qt::UserRole, tag);
        }
    }
    updateTotals();
#else
    // CSV 导入
    for (const QString &file : files)
    {
        QFile f(file);
        if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
            continue;
        QTextStream in(&f);
        bool header = true;
        while (!in.atEnd())
        {
            QString line = in.readLine();
            if (header)
            {
                header = false;
                continue;
            }
            QStringList cols = line.split(",");
            if (cols.size() < 7)
                continue;

            int newRow = 0;
            m_table->insertRow(newRow);
            auto setCell = [&](int col, const QString &text)
            {
                m_table->setItem(newRow, col, new QTableWidgetItem(text));
            };
            setCell(0, QString::number(m_table->rowCount()));
            setCell(1, cols.value(0));
            setCell(2, cols.value(1));
            setCell(3, cols.value(2));
            setCell(4, cols.value(3));
            setCell(5, cols.value(4));
            setCell(6, cols.value(5));
            setCell(7, cols.value(6));
            setCell(8, cols.value(7));

            QVariantMap tag;
            tag["barcode"] = QString();
            tag["qty"] = cols.value(5).toInt();
            tag["amt"] = cols.value(6).toFloat();
            m_table->item(newRow, 0)->setData(Qt::UserRole, tag);
        }
    }
    updateTotals();
#endif
}

void MainWindow::onExportData()
{
    CommonFunctions::exportToExcel(m_table, QStringLiteral("喊单明细"),
                                   QStringLiteral("數量,金額"));
}

void MainWindow::onFailRecords()
{
    FailRecordDialog dlg(this);
    dlg.exec();
}

void MainWindow::onRecalculate()
{
    updateTotals();
}

void MainWindow::onVoiceSetting()
{
    VoiceSettingDialog dlg(this);
    dlg.exec();
}

void MainWindow::onSearchCustomer()
{
    SearchCustomerDialog dlg(this);
    dlg.exec();
}

void MainWindow::onTimeSetting()
{
    TimeSettingDialog dlg(this);
    dlg.exec();
}

void MainWindow::onManualBarcode()
{
    ManualBarcodeDialog dlg(this);
    dlg.exec();
}

void MainWindow::onManualAdd()
{
    EditInfoDialog dlg(QStringLiteral("手工新增"), this);
    if (dlg.exec() == QDialog::Accepted)
    {
        int qty = dlg.quantity().trimmed().toInt();
        float amt = dlg.amount().trimmed().toFloat();
        QString manualCode = QStringLiteral("MANUAL-%1-%2")
                                 .arg(QDateTime::currentMSecsSinceEpoch())
                                 .arg(QUuid::createUuid().toString(QUuid::Id128));

        int newRow = 0;
        m_table->insertRow(newRow);
        auto setCell = [&](int col, const QString &text)
        {
            m_table->setItem(newRow, col, new QTableWidgetItem(text));
        };
        setCell(0, QString::number(m_table->rowCount()));
        setCell(1, dlg.customer());
        setCell(2, dlg.code());
        setCell(3, dlg.shoutOrder());
        setCell(4, dlg.date());
        setCell(5, dlg.productName());
        setCell(6, QString::number(qty));
        setCell(7, QString::number(amt));
        setCell(8, dlg.anchor());

        QVariantMap tag;
        tag["barcode"] = manualCode;
        tag["qty"] = qty;
        tag["amt"] = amt;
        m_table->item(newRow, 0)->setData(Qt::UserRole, tag);

        m_barcodeSet.insert(manualCode);

        ScanCache cache;
        cache.条码 = manualCode;
        cache.客人 = dlg.customer();
        cache.编码 = dlg.code();
        cache.喊单 = dlg.shoutOrder();
        cache.日期 = dlg.date();
        cache.品名 = dlg.productName();
        cache.数量 = qty;
        cache.金额 = amt;
        cache.主播 = dlg.anchor();
        cache.创建Ticks = QDateTime::currentMSecsSinceEpoch();
        Database::instance().writeScanCache(cache);

        updateTotals();
    }
}

void MainWindow::onCodeSort()
{
    // 按编码列(2)排序
    struct RowData
    {
        QStringList texts;
        QVariantMap tag;
    };
    QList<RowData> rows;
    for (int r = 0; r < m_table->rowCount(); ++r)
    {
        RowData rd;
        for (int c = 0; c < m_table->columnCount(); ++c)
        {
            auto *item = m_table->item(r, c);
            rd.texts << (item ? item->text() : QString());
        }
        auto *item0 = m_table->item(r, 0);
        if (item0)
            rd.tag = item0->data(Qt::UserRole).toMap();
        rows.append(rd);
    }
    std::sort(rows.begin(), rows.end(), [](const RowData &a, const RowData &b)
              { return a.texts.value(2) < b.texts.value(2); });

    m_table->setRowCount(0);
    for (int i = 0; i < rows.size(); ++i)
    {
        m_table->insertRow(i);
        rows[i].texts[0] = QString::number(i + 1);
        for (int c = 0; c < rows[i].texts.size(); ++c)
        {
            m_table->setItem(i, c, new QTableWidgetItem(rows[i].texts[c]));
        }
        m_table->item(i, 0)->setData(Qt::UserRole, rows[i].tag);
    }
    updateTotals();
}

void MainWindow::onEnableSort()
{
    GlobalVars::开启排序 = true;
    CommonFunctions::printLog(QStringLiteral("排序状态:") +
                              (GlobalVars::开启排序 ? QStringLiteral("开启") : QStringLiteral("关闭")));
}

// ========================= 表格操作 =========================

void MainWindow::onTableDoubleClicked(int row, int /*col*/)
{
    if (row < 0 || row >= m_table->rowCount())
        return;

    auto cellText = [&](int c) -> QString
    {
        auto *item = m_table->item(row, c);
        return item ? item->text() : QString();
    };

    EditInfoDialog dlg(QStringLiteral("编辑明细"), this);
    dlg.setCustomer(cellText(1));
    dlg.setCode(cellText(2));
    dlg.setShoutOrder(cellText(3));
    dlg.setDate(cellText(4));
    dlg.setProductName(cellText(5));
    dlg.setQuantity(cellText(6));
    dlg.setAmount(cellText(7));
    dlg.setAnchor(cellText(8));

    if (dlg.exec() == QDialog::Accepted)
    {
        auto setCellText = [&](int c, const QString &text)
        {
            if (!m_table->item(row, c))
                m_table->setItem(row, c, new QTableWidgetItem());
            m_table->item(row, c)->setText(text);
        };
        setCellText(1, dlg.customer());
        setCellText(2, dlg.code());
        setCellText(3, dlg.shoutOrder());
        setCellText(4, dlg.date());
        setCellText(5, dlg.productName());
        setCellText(6, dlg.quantity());
        setCellText(7, dlg.amount());
        setCellText(8, dlg.anchor());

        auto *item0 = m_table->item(row, 0);
        if (item0)
        {
            QVariantMap tag = item0->data(Qt::UserRole).toMap();
            tag["qty"] = dlg.quantity().toInt();
            tag["amt"] = dlg.amount().toFloat();
            item0->setData(Qt::UserRole, tag);
        }
        updateTotals();
    }
}

void MainWindow::onShowDetail()
{
    int row = m_table->currentRow();
    if (row < 0)
        return;

    auto *item = m_table->item(row, 1);
    if (!item)
        return;
    QString account = item->text();

    auto details = DetailHelper::getOrderDetails(m_table, account);
    EditDetailDialog dlg(details, this);
    dlg.exec();
}

void MainWindow::onDeleteItem()
{
    int row = m_table->currentRow();
    if (row < 0)
        return;

    auto *item0 = m_table->item(row, 0);
    if (item0)
    {
        QVariantMap tag = item0->data(Qt::UserRole).toMap();
        QString barcode = tag.value("barcode").toString();
        if (!barcode.isEmpty())
        {
            m_barcodeSet.remove(barcode);
            Database::instance().deleteScanCache(barcode);
        }
    }
    m_table->removeRow(row);
    renumberRows();
    updateTotals();
}

void MainWindow::onClearLog()
{
    m_logEdit->clear();
}

void MainWindow::onHeaderClicked(int section)
{
    if (!GlobalVars::开启排序)
    {
        CommonFunctions::printLog(QStringLiteral("排序未开启,请先点击菜单中的'开启排序'"));
        return;
    }

    if (section == m_sortColumn)
    {
        m_sortOrder = (m_sortOrder == Qt::AscendingOrder) ? Qt::DescendingOrder : Qt::AscendingOrder;
    }
    else
    {
        m_sortColumn = section;
        m_sortOrder = Qt::AscendingOrder;
    }

    // 检查是否为数字列
    bool allNumeric = true;
    bool hasValue = false;
    for (int r = 0; r < m_table->rowCount(); ++r)
    {
        auto *item = m_table->item(r, section);
        if (!item || item->text().trimmed().isEmpty())
            continue;
        hasValue = true;
        bool ok;
        item->text().toDouble(&ok);
        if (!ok)
        {
            allNumeric = false;
            break;
        }
    }
    if (!hasValue)
        allNumeric = false;

    // 收集行数据排序
    struct RowData
    {
        QStringList texts;
        QVariantMap tag;
    };
    QList<RowData> rows;
    for (int r = 0; r < m_table->rowCount(); ++r)
    {
        RowData rd;
        for (int c = 0; c < m_table->columnCount(); ++c)
        {
            auto *item = m_table->item(r, c);
            rd.texts << (item ? item->text() : QString());
        }
        auto *item0 = m_table->item(r, 0);
        if (item0)
            rd.tag = item0->data(Qt::UserRole).toMap();
        rows.append(rd);
    }

    int col = section;
    bool asc = (m_sortOrder == Qt::AscendingOrder);
    std::sort(rows.begin(), rows.end(), [col, allNumeric, asc](const RowData &a, const RowData &b)
              {
        int cmp;
        if (allNumeric) {
            double va = a.texts.value(col).toDouble();
            double vb = b.texts.value(col).toDouble();
            cmp = (va < vb) ? -1 : (va > vb) ? 1 : 0;
        } else {
            cmp = QString::compare(a.texts.value(col), b.texts.value(col));
        }
        return asc ? cmp < 0 : cmp > 0; });

    m_table->setRowCount(0);
    for (int i = 0; i < rows.size(); ++i)
    {
        m_table->insertRow(i);
        for (int c = 0; c < rows[i].texts.size(); ++c)
        {
            m_table->setItem(i, c, new QTableWidgetItem(rows[i].texts[c]));
        }
        m_table->item(i, 0)->setData(Qt::UserRole, rows[i].tag);
    }
}
