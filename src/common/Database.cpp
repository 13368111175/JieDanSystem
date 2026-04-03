#include "Database.h"
#include "CommonFunctions.h"
#include "PlatformHelper.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QCoreApplication>
#include <QDir>
#include <QMutex>
#include <QMutexLocker>
#include <QDateTime>

static QMutex s_dbMutex;

Database &Database::instance()
{
    static Database inst;
    return inst;
}

void Database::init()
{
    if (m_inited)
        return;
    
    // 使用平台特定的日志目录存储数据库
    QString dbDir = PlatformHelper::getLogDirPath();
    QDir().mkpath(dbDir);
    m_dbPath = QDir(dbDir).filePath("log.db");

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "main");
    db.setDatabaseName(m_dbPath);
    if (!db.open())
    {
        CommonFunctions::printLog(QStringLiteral("数据库错误: ") + db.lastError().text());
        return;
    }
    createTables();
    m_inited = true;
    CommonFunctions::printLog(QStringLiteral("数据库初始化完成"));
}

void Database::createTables()
{
    QSqlDatabase db = QSqlDatabase::database("main");
    QSqlQuery q(db);
    q.exec("CREATE TABLE IF NOT EXISTS Logs ("
           "Id INTEGER PRIMARY KEY AUTOINCREMENT,"
           "日期 TEXT DEFAULT '',"
           "客户 TEXT DEFAULT '')");
    q.exec("CREATE TABLE IF NOT EXISTS ScanCache ("
           "条码 TEXT PRIMARY KEY,"
           "客人 TEXT DEFAULT '',"
           "编码 TEXT DEFAULT '',"
           "喊单 TEXT DEFAULT '',"
           "日期 TEXT DEFAULT '',"
           "品名 TEXT DEFAULT '',"
           "数量 INTEGER DEFAULT 0,"
           "金额 REAL DEFAULT 0,"
           "主播 TEXT DEFAULT '',"
           "创建Ticks INTEGER DEFAULT 0)");
}

// ---------- 日志 ----------
void Database::writeLog(const QString &日期, const QString &客户)
{
    QMutexLocker lock(&s_dbMutex);
    QSqlDatabase db = QSqlDatabase::database("main");
    QSqlQuery q(db);
    q.prepare("INSERT INTO Logs (日期, 客户) VALUES (?, ?)");
    q.addBindValue(日期);
    q.addBindValue(客户);
    if (!q.exec())
    {
        CommonFunctions::printLog(QStringLiteral("写入错误"));
    }
}

QList<LogRecord> Database::readAllLogs()
{
    QMutexLocker lock(&s_dbMutex);
    QList<LogRecord> result;
    QSqlDatabase db = QSqlDatabase::database("main");
    QSqlQuery q(db);
    q.exec("SELECT Id, 日期, 客户 FROM Logs");
    while (q.next())
    {
        LogRecord r;
        r.id = q.value(0).toInt();
        r.日期 = q.value(1).toString();
        r.客户 = q.value(2).toString();
        result.append(r);
    }
    return result;
}

void Database::clearLogs()
{
    QMutexLocker lock(&s_dbMutex);
    QSqlDatabase db = QSqlDatabase::database("main");
    QSqlQuery q(db);
    q.exec("DELETE FROM Logs");
}

// ---------- 扫码缓存 ----------
void Database::writeScanCache(const ScanCache &cache)
{
    QMutexLocker lock(&s_dbMutex);
    QSqlDatabase db = QSqlDatabase::database("main");
    QSqlQuery q(db);
    qint64 ticks = cache.创建Ticks > 0 ? cache.创建Ticks
                                       : QDateTime::currentMSecsSinceEpoch();
    q.prepare("INSERT OR REPLACE INTO ScanCache "
              "(条码, 客人, 编码, 喊单, 日期, 品名, 数量, 金额, 主播, 创建Ticks) "
              "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)");
    q.addBindValue(cache.条码);
    q.addBindValue(cache.客人);
    q.addBindValue(cache.编码);
    q.addBindValue(cache.喊单);
    q.addBindValue(cache.日期);
    q.addBindValue(cache.品名);
    q.addBindValue(cache.数量);
    q.addBindValue(static_cast<double>(cache.金额));
    q.addBindValue(cache.主播);
    q.addBindValue(ticks);
    if (!q.exec())
    {
        CommonFunctions::printLog(QStringLiteral("缓存写入错误: ") + q.lastError().text());
    }
}

QList<ScanCache> Database::readScanCache()
{
    QMutexLocker lock(&s_dbMutex);
    QList<ScanCache> result;
    QSqlDatabase db = QSqlDatabase::database("main");
    QSqlQuery q(db);
    q.exec("SELECT 条码, 客人, 编码, 喊单, 日期, 品名, 数量, 金额, 主播, 创建Ticks "
           "FROM ScanCache ORDER BY 创建Ticks ASC");
    while (q.next())
    {
        ScanCache c;
        c.条码 = q.value(0).toString();
        c.客人 = q.value(1).toString();
        c.编码 = q.value(2).toString();
        c.喊单 = q.value(3).toString();
        c.日期 = q.value(4).toString();
        c.品名 = q.value(5).toString();
        c.数量 = q.value(6).toInt();
        c.金额 = q.value(7).toFloat();
        c.主播 = q.value(8).toString();
        c.创建Ticks = q.value(9).toLongLong();
        result.append(c);
    }
    return result;
}

void Database::deleteScanCache(const QString &条码)
{
    if (条码.trimmed().isEmpty())
        return;
    QMutexLocker lock(&s_dbMutex);
    QSqlDatabase db = QSqlDatabase::database("main");
    QSqlQuery q(db);
    q.prepare("DELETE FROM ScanCache WHERE 条码 = ?");
    q.addBindValue(条码.trimmed());
    q.exec();
}

void Database::clearScanCache()
{
    QMutexLocker lock(&s_dbMutex);
    QSqlDatabase db = QSqlDatabase::database("main");
    QSqlQuery q(db);
    q.exec("DELETE FROM ScanCache");
}
