#include "FailRecordDialog.h"
#include "common/Database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QInputDialog>
#include <QMessageBox>
#include <QMap>
#include "ElaPushButton.h"

FailRecordDialog::FailRecordDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("失败记录"));
    resize(500, 400);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto *layout = new QVBoxLayout(this);

    // 工具栏
    auto *toolbar = new QHBoxLayout;
    auto *refreshBtn = new ElaPushButton(QStringLiteral("刷新"), this);
    auto *clearBtn = new ElaPushButton(QStringLiteral("清空"), this);
    toolbar->addWidget(refreshBtn);
    toolbar->addWidget(clearBtn);
    toolbar->addStretch();
    layout->addLayout(toolbar);

    // 日志区域
    m_logEdit = new QTextEdit(this);
    m_logEdit->setReadOnly(true);
    layout->addWidget(m_logEdit, 1);

    connect(refreshBtn, &ElaPushButton::clicked, this, &FailRecordDialog::onRefresh);
    connect(clearBtn, &ElaPushButton::clicked, this, &FailRecordDialog::onClear);
}

void FailRecordDialog::onRefresh()
{
    m_logEdit->clear();
    auto logs = Database::instance().readAllLogs();

    // 按日期分组
    QMap<QString, QStringList> grouped;
    for (const auto &log : logs)
    {
        grouped[log.日期].append(log.客户);
    }

    for (auto it = grouped.begin(); it != grouped.end(); ++it)
    {
        m_logEdit->append(QString());
        m_logEdit->append("----------------------------");
        m_logEdit->append(it.key());
        for (const QString &customer : it.value())
        {
            m_logEdit->append(customer);
        }
        m_logEdit->append("----------------------------");
    }
}

void FailRecordDialog::onClear()
{
    bool ok;
    QString input = QInputDialog::getText(this,
                                          QStringLiteral("密码:123456"),
                                          QStringLiteral("密码:123456"),
                                          QLineEdit::Normal, QString(), &ok);

    if (ok && input == "123456")
    {
        Database::instance().clearLogs();
        QMessageBox::information(this, QString(), QStringLiteral("清空完成"));
        m_logEdit->clear();
    }
}
