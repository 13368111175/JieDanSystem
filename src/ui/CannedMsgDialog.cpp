#include "CannedMsgDialog.h"
#include "common/ConfigManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include "ElaLineEdit.h"
#include "ElaPushButton.h"
#include "ElaText.h"
#include "ElaCheckBox.h"

CannedMsgDialog::CannedMsgDialog(const QStringList &customers, QWidget *parent)
    : QDialog(parent), m_customers(customers)
{
    setWindowTitle(QStringLiteral("发送设定"));
    resize(500, 500);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto *layout = new QVBoxLayout(this);
    layout->setSpacing(10);
    layout->setContentsMargins(16, 12, 16, 12);

    // 链接关键字
    auto *linkRow = new QHBoxLayout;
    auto *linkLabel = new ElaText(QStringLiteral("链接关键字"), this);
    linkLabel->setTextPixelSize(14);
    m_linkKeyEdit = new ElaLineEdit(this);
    m_linkKeyEdit->setFixedHeight(32);
    linkRow->addWidget(linkLabel);
    linkRow->addWidget(m_linkKeyEdit, 1);
    layout->addLayout(linkRow);

    // 罐头信息
    auto *cannedLabel = new ElaText(QStringLiteral("罐头信息"), this);
    cannedLabel->setTextPixelSize(14);
    layout->addWidget(cannedLabel);
    m_cannedEdit = new QTextEdit(this);
    m_cannedEdit->setMaximumHeight(100);
    layout->addWidget(m_cannedEdit);

    // 客人列表
    auto *custLabel = new ElaText(QStringLiteral("客人列表 (可编辑, 每行一个)"), this);
    custLabel->setTextPixelSize(14);
    layout->addWidget(custLabel);
    m_customerEdit = new QTextEdit(this);
    layout->addWidget(m_customerEdit, 1);

    // 锁住聊聊
    m_lockCheck = new ElaCheckBox(QStringLiteral("锁住聊聊"), this);
    layout->addWidget(m_lockCheck);

    // 确定按钮
    auto *btnRow = new QHBoxLayout;
    btnRow->addStretch();
    auto *confirmBtn = new ElaPushButton(QStringLiteral("确定"), this);
    confirmBtn->setFixedSize(100, 36);
    btnRow->addWidget(confirmBtn);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    connect(confirmBtn, &ElaPushButton::clicked, this, &CannedMsgDialog::onConfirm);

    // 加载保存的设置
    m_linkKeyEdit->setText(ConfigManager::instance().readStr("linkKeyword"));
    m_cannedEdit->setText(ConfigManager::instance().readStr("cannedMsg"));
    m_customerEdit->setText(customers.join("\n"));
}

void CannedMsgDialog::onConfirm()
{
    ConfigManager::instance().saveStr("linkKeyword", m_linkKeyEdit->text());
    ConfigManager::instance().saveStr("cannedMsg", m_cannedEdit->toPlainText());
    accept();
}

QString CannedMsgDialog::cannedMessage() const
{
    return m_cannedEdit->toPlainText().trimmed();
}

QString CannedMsgDialog::linkKeyword() const
{
    return m_linkKeyEdit->text().trimmed();
}

QStringList CannedMsgDialog::customerList() const
{
    return m_customerEdit->toPlainText().split("\n", Qt::SkipEmptyParts);
}

bool CannedMsgDialog::lockChat() const
{
    return m_lockCheck->isChecked();
}
