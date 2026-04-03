#include "SearchCustomerDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include "ElaPushButton.h"
#include "ElaText.h"

SearchCustomerDialog::SearchCustomerDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("搜寻客人"));
    resize(350, 300);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto *layout = new QVBoxLayout(this);
    layout->setSpacing(10);
    layout->setContentsMargins(16, 12, 16, 12);

    auto *label = new ElaText(QStringLiteral("客人列表 (每行一个)"), this);
    label->setTextPixelSize(14);
    layout->addWidget(label);

    m_customerEdit = new QTextEdit(this);
    layout->addWidget(m_customerEdit, 1);

    auto *btnRow = new QHBoxLayout;
    btnRow->addStretch();
    auto *confirmBtn = new ElaPushButton(QStringLiteral("确认"), this);
    confirmBtn->setFixedSize(80, 32);
    btnRow->addWidget(confirmBtn);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    connect(confirmBtn, &ElaPushButton::clicked, this, &SearchCustomerDialog::onConfirm);
}

void SearchCustomerDialog::onConfirm()
{
    accept();
}

QStringList SearchCustomerDialog::customers() const
{
    return m_customerEdit->toPlainText().split("\n", Qt::SkipEmptyParts);
}
