#pragma once
#include <QString>
#include <QStringList>
#include <QList>
#include <QTableWidget>
#include "DataModels.h"

/**
 * 获取明细 - 对应原 C# 获取明细类
 */
class DetailHelper
{
public:
    // 从 QTableWidget 获取所有明细
    static QList<OrderDetail> getOrderDetails(QTableWidget *table);

    // 按指定帐号过滤
    static QList<OrderDetail> getOrderDetails(QTableWidget *table, const QString &account);

    // 按帐号列表过滤
    static QList<OrderDetail> getOrderDetails(QTableWidget *table, const QStringList &accounts);

    // 获取客人汇总列表
    static QStringList getCustomerSummary(const QList<OrderDetail> &details, const QString &customer);

    // 获取客人明细列表 (用于发送/显示)
    static QStringList getCustomerDetailList(const QList<OrderDetail> &details, const QString &customer);

private:
    DetailHelper() = delete;
    static QList<OrderDetail> getOrderDetailsFiltered(
        QTableWidget *table, std::function<bool(int row)> filter);
};
