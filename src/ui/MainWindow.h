#pragma once
#include "ElaWindow.h"
#include <QSet>
#include <QVariant>

class QTableWidget;
class QTextEdit;
class QSplitter;
class QLabel;
class ElaPushButton;
class ElaToolButton;
class ElaMenu;

struct BarcodeStore;

/**
 * 主控窗体 - 对应原 C# 主控窗体
 */
class MainWindow : public ElaWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    // 供外部访问
    QTableWidget *orderTable() const { return m_table; }
    QTextEdit *logWidget() const { return m_logEdit; }

    // 处理条码输入 (公开, 供手工条码窗体调用)
    QString processBarcode(const QString &barcode);

    // 单例访问
    static MainWindow *self();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private slots:
    // 工具栏
    void onSendClicked();
    void onPauseClicked();
    void onStopClicked();
    void onLoadCacheClicked();

    // 菜单
    void onStatistics();
    void onClearData();
    void onImportData();
    void onExportData();
    void onFailRecords();
    void onRecalculate();
    void onVoiceSetting();
    void onSearchCustomer();
    void onTimeSetting();
    void onManualBarcode();
    void onManualAdd();
    void onCodeSort();
    void onEnableSort();

    // 列表操作
    void onTableDoubleClicked(int row, int col);
    void onShowDetail();
    void onDeleteItem();

    // 日志右键
    void onClearLog();

    // 列排序
    void onHeaderClicked(int section);

private:
    void initUI();
    void initToolBar();
    void initTable();
    void initConnections();
    void loadSettings();
    void saveColumnWidths();
    void updateTotals();
    void renumberRows();
    void loadScanCache();
    QString extractDate(const QString &barcode);

    // UI
    QWidget *m_centralPage;
    QSplitter *m_splitter;
    QTableWidget *m_table;
    QTextEdit *m_logEdit;
    QLabel *m_totalQtyLabel;
    QLabel *m_totalAmtLabel;

    // 工具栏按钮
    ElaPushButton *m_sendBtn;
    ElaPushButton *m_pauseBtn;
    ElaPushButton *m_stopBtn;
    ElaPushButton *m_loadCacheBtn;

    // 菜单
    ElaMenu *m_loginMenu;
    ElaMenu *m_actionMenu;
    ElaMenu *m_otherMenu;
    ElaMenu *m_tableContextMenu;
    ElaMenu *m_logContextMenu;

    // 状态
    QSet<QString> m_barcodeSet;
    QString m_barcodeBuffer;
    int m_sortColumn = -1;
    Qt::SortOrder m_sortOrder = Qt::AscendingOrder;

    static MainWindow *s_self;
};
