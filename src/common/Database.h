#pragma once
#include <QString>
#include <QList>
#include "DataModels.h"

/**
 * 数据库类 - 对应原 C# 数据库类
 * 使用 Qt SQL + SQLite
 */
class Database
{
public:
    static Database &instance();

    void init();

    // 日志
    void writeLog(const QString &日期, const QString &客户);
    QList<LogRecord> readAllLogs();
    void clearLogs();

    // 扫码缓存
    void writeScanCache(const ScanCache &cache);
    QList<ScanCache> readScanCache();
    void deleteScanCache(const QString &条码);
    void clearScanCache();

private:
    Database() = default;
    ~Database() = default;
    void createTables();
    QString m_dbPath;
    bool m_inited = false;
};
