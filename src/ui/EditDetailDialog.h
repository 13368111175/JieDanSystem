#pragma once
#include <QDialog>
#include <QList>
#include "common/DataModels.h"

class QTextEdit;

/**
 * 编辑明细对话框 - 对应原 C# 编辑明细窗体
 * 显示客人的所有喊单明细
 */
class EditDetailDialog : public QDialog
{
    Q_OBJECT
public:
    explicit EditDetailDialog(const QList<OrderDetail> &details, QWidget *parent = nullptr);

private:
    QTextEdit *m_textEdit;
    QList<OrderDetail> m_details;
};
