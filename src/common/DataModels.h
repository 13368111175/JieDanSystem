#pragma once
#include <QString>
#include <QList>

/**
 * 数据模型 - 对应原 C# 数据模型
 */

// 条码查询结果
struct BarcodeResult
{
    int id = 0;
    QString logn; // 登入账号
    QString code; // 条码
    QString live; // 直播
    QString mess; // 喊单信息
    QString nume; // 编码
    QString time; // 时间
    QString user; // 客户名
    QString name; // 品名
    QString crea; // 主播/创建人
    bool upiu = false;
};

// 客人结单明细
struct OrderDetail
{
    QString 序号;
    QString 客人;
    QString 编码;
    QString 喊单;
    QString 品名;
    QString 日期;
    int 数量 = 0;
    double 金额 = 0.0;
};

// Excel 导入模型
struct ExcelImportRow
{
    QString 帐号;
    QString 编码;
    QString 喊单;
    QString 日期;
    QString 品名;
    QString 主播;
    int 数量 = 0;
    double 金额 = 0.0;
};

// 条码存储 (用于 Tag)
struct BarcodeStore
{
    QString 条码;
    int 数量 = 0;
    float 金额 = 0.0f;
};

// 聊聊参数
struct ChatParam
{
    QString 名称;
    QStringList 罐头;
    QStringList 内容;
};

// 扫码缓存 (SQLite 表)
struct ScanCache
{
    QString 条码;
    QString 客人;
    QString 编码;
    QString 喊单;
    QString 日期;
    QString 品名;
    int 数量 = 0;
    float 金额 = 0.0f;
    QString 主播;
    qint64 创建Ticks = 0;
};

// 日志记录 (SQLite 表)
struct LogRecord
{
    int id = 0;
    QString 日期;
    QString 客户;
};
