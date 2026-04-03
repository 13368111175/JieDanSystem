#include "EditInfoDialog.h"
#include "common/ConfigManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include "ElaLineEdit.h"
#include "ElaPushButton.h"
#include "ElaText.h"

EditInfoDialog::EditInfoDialog(const QString &title, QWidget *parent)
    : QDialog(parent), m_title(title)
{
    setWindowTitle(title);
    setFixedSize(400, 420);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto *layout = new QVBoxLayout(this);
    layout->setSpacing(10);
    layout->setContentsMargins(20, 16, 20, 16);

    auto addRow = [&](const QString &label) -> ElaLineEdit *
    {
        auto *row = new QHBoxLayout;
        auto *lbl = new ElaText(label, this);
        lbl->setTextPixelSize(14);
        lbl->setFixedWidth(50);
        auto *edit = new ElaLineEdit(this);
        edit->setFixedHeight(32);
        row->addWidget(lbl);
        row->addWidget(edit, 1);
        layout->addLayout(row);
        return edit;
    };

    m_customerEdit = addRow(QStringLiteral("客人"));
    m_codeEdit = addRow(QStringLiteral("编码"));
    m_shoutEdit = addRow(QStringLiteral("喊单"));
    m_nameEdit = addRow(QStringLiteral("品名"));
    m_dateEdit = addRow(QStringLiteral("日期"));
    m_qtyEdit = addRow(QStringLiteral("数量"));
    m_amtEdit = addRow(QStringLiteral("金额"));
    m_anchorEdit = addRow(QStringLiteral("主播"));

    layout->addSpacing(8);

    auto *btnRow = new QHBoxLayout;
    btnRow->addStretch();
    auto *confirmBtn = new ElaPushButton(QStringLiteral("确认"), this);
    confirmBtn->setFixedSize(100, 36);
    btnRow->addWidget(confirmBtn);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    connect(confirmBtn, &ElaPushButton::clicked, this, &EditInfoDialog::onConfirm);

    // 手工新增模式: 加载上次保存的值
    if (m_title == QStringLiteral("手工新增"))
    {
        auto &cfg = ConfigManager::instance();
        m_customerEdit->setText(cfg.readStr("manual_customer"));
        m_codeEdit->setText(cfg.readStr("manual_code"));
        m_shoutEdit->setText(cfg.readStr("manual_shout"));
        m_nameEdit->setText(cfg.readStr("manual_name"));
        m_dateEdit->setText(cfg.readStr("manual_date"));
        m_qtyEdit->setText(cfg.readStr("manual_qty"));
        m_amtEdit->setText(cfg.readStr("manual_amt"));
        m_anchorEdit->setText(cfg.readStr("manual_anchor"));
    }
}

void EditInfoDialog::onConfirm()
{
    if (m_title == QStringLiteral("手工新增"))
    {
        auto &cfg = ConfigManager::instance();
        cfg.saveStr("manual_customer", m_customerEdit->text());
        cfg.saveStr("manual_code", m_codeEdit->text());
        cfg.saveStr("manual_shout", m_shoutEdit->text());
        cfg.saveStr("manual_name", m_nameEdit->text());
        cfg.saveStr("manual_date", m_dateEdit->text());
        cfg.saveStr("manual_qty", m_qtyEdit->text());
        cfg.saveStr("manual_amt", m_amtEdit->text());
        cfg.saveStr("manual_anchor", m_anchorEdit->text());
    }
    accept();
}

// 设置字段
void EditInfoDialog::setCustomer(const QString &v) { m_customerEdit->setText(v); }
void EditInfoDialog::setCode(const QString &v) { m_codeEdit->setText(v); }
void EditInfoDialog::setShoutOrder(const QString &v) { m_shoutEdit->setText(v); }
void EditInfoDialog::setProductName(const QString &v) { m_nameEdit->setText(v); }
void EditInfoDialog::setDate(const QString &v) { m_dateEdit->setText(v); }
void EditInfoDialog::setQuantity(const QString &v) { m_qtyEdit->setText(v); }
void EditInfoDialog::setAmount(const QString &v) { m_amtEdit->setText(v); }
void EditInfoDialog::setAnchor(const QString &v) { m_anchorEdit->setText(v); }

// 获取字段
QString EditInfoDialog::customer() const { return m_customerEdit->text(); }
QString EditInfoDialog::code() const { return m_codeEdit->text(); }
QString EditInfoDialog::shoutOrder() const { return m_shoutEdit->text(); }
QString EditInfoDialog::productName() const { return m_nameEdit->text(); }
QString EditInfoDialog::date() const { return m_dateEdit->text(); }
QString EditInfoDialog::quantity() const { return m_qtyEdit->text(); }
QString EditInfoDialog::amount() const { return m_amtEdit->text(); }
QString EditInfoDialog::anchor() const { return m_anchorEdit->text(); }
