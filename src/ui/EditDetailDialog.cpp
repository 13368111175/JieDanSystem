#include "EditDetailDialog.h"
#include <QVBoxLayout>
#include <QTextEdit>

EditDetailDialog::EditDetailDialog(const QList<OrderDetail> &details, QWidget *parent)
    : QDialog(parent), m_details(details)
{
    setWindowTitle(QStringLiteral("喊单明细"));
    resize(500, 400);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto *layout = new QVBoxLayout(this);
    m_textEdit = new QTextEdit(this);
    m_textEdit->setReadOnly(true);
    layout->addWidget(m_textEdit);

    // 显示明细
    int totalQty = 0;
    double totalAmt = 0;
    for (const auto &d : m_details)
    {
        m_textEdit->append(QStringLiteral("%1 %2 數量:%3 金額:%4")
                               .arg(d.客人, d.喊单)
                               .arg(d.数量)
                               .arg(d.金额));
        totalQty += d.数量;
        totalAmt += d.金额;
    }
    m_textEdit->append(QStringLiteral("數量:%1, 金額:%2").arg(totalQty).arg(totalAmt));
}
