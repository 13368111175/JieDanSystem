#include "TimeSettingDialog.h"
#include "common/GlobalVars.h"
#include "common/ConfigManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "ElaLineEdit.h"
#include "ElaPushButton.h"
#include "ElaText.h"
#include "ElaCheckBox.h"

TimeSettingDialog::TimeSettingDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("时间设置"));
    setFixedSize(380, 280);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto *layout = new QVBoxLayout(this);
    layout->setSpacing(10);
    layout->setContentsMargins(20, 16, 20, 16);

    auto addRow = [&](const QString &label, int defaultVal) -> ElaLineEdit *
    {
        auto *row = new QHBoxLayout;
        auto *lbl = new ElaText(label, this);
        lbl->setTextPixelSize(14);
        lbl->setFixedWidth(80);
        auto *edit = new ElaLineEdit(this);
        edit->setFixedHeight(32);
        edit->setText(QString::number(defaultVal));
        row->addWidget(lbl);
        row->addWidget(edit, 1);
        layout->addLayout(row);
        return edit;
    };

    m_searchWaitEdit = addRow(QStringLiteral("搜寻等待"), GlobalVars::搜寻等待);
    m_judgeWaitEdit = addRow(QStringLiteral("判断等待"), GlobalVars::判断等待);
    m_defaultWaitEdit = addRow(QStringLiteral("默认等待"), GlobalVars::默认等待);

    // 恢复对话复选框
    m_restoreChatCheck = new ElaCheckBox(QStringLiteral("恢复对话"), this);
    m_restoreChatCheck->setChecked(GlobalVars::恢复对话);
    layout->addWidget(m_restoreChatCheck);

    layout->addSpacing(8);

    // 保存按钮
    auto *btnRow = new QHBoxLayout;
    btnRow->addStretch();
    auto *saveBtn = new ElaPushButton(QStringLiteral("保存"), this);
    saveBtn->setFixedSize(80, 32);
    btnRow->addWidget(saveBtn);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    layout->addStretch();

    connect(saveBtn, &ElaPushButton::clicked, this, &TimeSettingDialog::onSave);
}

void TimeSettingDialog::onSave()
{
    GlobalVars::搜寻等待 = m_searchWaitEdit->text().toInt();
    GlobalVars::判断等待 = m_judgeWaitEdit->text().toInt();
    GlobalVars::默认等待 = m_defaultWaitEdit->text().toInt();
    GlobalVars::恢复对话 = m_restoreChatCheck->isChecked();

    auto &cfg = ConfigManager::instance();
    cfg.saveBool("restoreChat", GlobalVars::恢复对话);
    cfg.saveInt("searchWait", GlobalVars::搜寻等待);
    cfg.saveInt("judgeWait", GlobalVars::判断等待);
    cfg.saveInt("defaultWait", GlobalVars::默认等待);

    accept();
}
