#include "DetailHelper.h"
#include <functional>
#include <QSet>

static QString cellText(QTableWidget *t, int row, int col)
{
    auto *item = t->item(row, col);
    return item ? item->text() : QString();
}

QList<OrderDetail> DetailHelper::getOrderDetailsFiltered(
    QTableWidget *table, std::function<bool(int)> filter)
{
    QList<OrderDetail> result;
    if (!table)
        return result;

    for (int r = 0; r < table->rowCount(); ++r)
    {
        if (!filter(r))
            continue;
        OrderDetail d;
        d.序号 = cellText(table, r, 0);
        d.客人 = cellText(table, r, 1);
        d.编码 = cellText(table, r, 2);
        d.喊单 = cellText(table, r, 3);
        d.日期 = cellText(table, r, 4);
        d.品名 = cellText(table, r, 5);
        d.数量 = cellText(table, r, 6).toInt();
        d.金额 = cellText(table, r, 7).toDouble();
        result.append(d);
    }
    return result;
}

QList<OrderDetail> DetailHelper::getOrderDetails(QTableWidget *table)
{
    return getOrderDetailsFiltered(table, [](int)
                                   { return true; });
}

QList<OrderDetail> DetailHelper::getOrderDetails(QTableWidget *table, const QString &account)
{
    return getOrderDetailsFiltered(table, [&](int r)
                                   { return cellText(table, r, 1).trimmed() == account.trimmed(); });
}

QList<OrderDetail> DetailHelper::getOrderDetails(QTableWidget *table, const QStringList &accounts)
{
    if (accounts.isEmpty())
        return getOrderDetails(table);
    QSet<QString> accSet;
    for (const QString &a : accounts)
        accSet.insert(a.trimmed());
    return getOrderDetailsFiltered(table, [&](int r)
                                   {
        QString user = cellText(table, r, 1).trimmed();
        for (const QString &a : accSet) {
            if (a.contains(user)) return true;
        }
        return false; });
}

QStringList DetailHelper::getCustomerSummary(const QList<OrderDetail> &details,
                                             const QString &customer)
{
    int totalQty = 0;
    double totalAmt = 0;
    for (const auto &d : details)
    {
        if (d.客人 == customer)
        {
            totalQty += d.数量;
            totalAmt += d.金额;
        }
    }
    return {QStringLiteral("%1 數量:%2  金額:%3").arg(customer).arg(totalQty).arg(totalAmt)};
}

QStringList DetailHelper::getCustomerDetailList(const QList<OrderDetail> &details,
                                                const QString &customer)
{
    QList<OrderDetail> filtered;
    for (const auto &d : details)
    {
        if (d.客人 == customer)
            filtered.append(d);
    }

    QStringList result;
    int totalQty = 0;
    double totalAmt = 0;
    QString firstCode;

    for (int i = 0; i < filtered.size(); ++i)
    {
        const auto &d = filtered[i];
        totalQty += d.数量;
        totalAmt += d.金额;
        if (firstCode.isEmpty())
            firstCode = d.编码;
        QString namePart = d.品名.isEmpty() ? QString() : QStringLiteral("[%1]").arg(d.品名);
        result.append(QStringLiteral("%1.日期:%2,喊單:%3%4,數量:%5,金額:%6")
                          .arg(i + 1)
                          .arg(d.日期, d.喊单, namePart)
                          .arg(d.数量)
                          .arg(d.金额));
    }

    result.prepend(QStringLiteral("親愛的客人:%1  編號:%2 您的喊單明细如下:")
                       .arg(customer, firstCode));
    result.append(QStringLiteral("合計 數量:%1  金額:%2").arg(totalQty).arg(totalAmt));
    return result;
}
