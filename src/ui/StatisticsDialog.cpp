#include "StatisticsDialog.h"
#include "common/DetailHelper.h"
#include "common/CommonFunctions.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QTableWidget>
#include <QSet>
#include "ElaPushButton.h"

StatisticsDialog::StatisticsDialog(QTableWidget *sourceTable, QWidget *parent)
    : QDialog(parent), m_sourceTable(sourceTable)
{
    setWindowTitle(QStringLiteral("统计分类"));
    resize(600, 500);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto *layout = new QVBoxLayout(this);

    // 工具栏
    auto *toolbar = new QHBoxLayout;
    auto *refreshBtn = new ElaPushButton(QStringLiteral("明细"), this);
    auto *summaryBtn = new ElaPushButton(QStringLiteral("汇总"), this);
    toolbar->addWidget(refreshBtn);
    toolbar->addWidget(summaryBtn);
    toolbar->addStretch();
    layout->addLayout(toolbar);

    // 显示区域
    m_displayEdit = new QTextEdit(this);
    m_displayEdit->setReadOnly(true);
    layout->addWidget(m_displayEdit, 1);

    connect(refreshBtn, &ElaPushButton::clicked, this, &StatisticsDialog::onRefresh);
    connect(summaryBtn, &ElaPushButton::clicked, this, &StatisticsDialog::onSummary);
}

void StatisticsDialog::onRefresh()
{
    if (!m_sourceTable)
        return;

    m_displayEdit->clear();
    CommonFunctions::clearLog();

    auto details = DetailHelper::getOrderDetails(m_sourceTable);
    QSet<QString> seen;
    QStringList customers;
    for (const auto &d : details)
    {
        if (!seen.contains(d.客人))
        {
            seen.insert(d.客人);
            customers.append(d.客人);
        }
    }

    for (const QString &customer : customers)
    {
        m_displayEdit->append(QString());
        auto lines = DetailHelper::getCustomerDetailList(details, customer);
        for (const QString &line : lines)
        {
            m_displayEdit->append(line);
        }
    }
}

void StatisticsDialog::onSummary()
{
    if (!m_sourceTable)
        return;

    m_displayEdit->clear();
    CommonFunctions::clearLog();

    auto details = DetailHelper::getOrderDetails(m_sourceTable);
    QSet<QString> seen;
    QStringList customers;
    for (const auto &d : details)
    {
        if (!seen.contains(d.客人))
        {
            seen.insert(d.客人);
            customers.append(d.客人);
        }
    }

    for (const QString &customer : customers)
    {
        auto lines = DetailHelper::getCustomerSummary(details, customer);
        for (const QString &line : lines)
        {
            m_displayEdit->append(line);
        }
    }
}
