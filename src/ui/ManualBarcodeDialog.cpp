#include "ManualBarcodeDialog.h"
#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "ElaLineEdit.h"
#include "ElaPushButton.h"
#include "ElaText.h"

ManualBarcodeDialog::ManualBarcodeDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("手工条码"));
    setFixedSize(350, 130);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto *layout = new QVBoxLayout(this);
    layout->setSpacing(10);
    layout->setContentsMargins(16, 12, 16, 12);

    auto *row = new QHBoxLayout;
    auto *label = new ElaText(QStringLiteral("条码"), this);
    label->setTextPixelSize(14);
    m_barcodeEdit = new ElaLineEdit(this);
    m_barcodeEdit->setFixedHeight(32);
    row->addWidget(label);
    row->addWidget(m_barcodeEdit, 1);
    layout->addLayout(row);

    auto *btnRow = new QHBoxLayout;
    btnRow->addStretch();
    auto *confirmBtn = new ElaPushButton(QStringLiteral("确认"), this);
    confirmBtn->setFixedSize(80, 32);
    btnRow->addWidget(confirmBtn);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    connect(confirmBtn, &ElaPushButton::clicked, this, &ManualBarcodeDialog::onConfirm);
    connect(m_barcodeEdit, &QLineEdit::returnPressed, this, &ManualBarcodeDialog::onConfirm);
}

void ManualBarcodeDialog::onConfirm()
{
    QString text = m_barcodeEdit->text().trimmed();
    if (!text.isEmpty())
    {
        MainWindow *mw = MainWindow::self();
        if (mw)
            mw->processBarcode(text);
        m_barcodeEdit->setFocus();
        m_barcodeEdit->selectAll();
    }
}
