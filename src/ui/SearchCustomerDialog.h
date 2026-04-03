#pragma once
#include <QDialog>
#include <QStringList>

class QTextEdit;

/**
 * 搜寻客人对话框 - 对应原 C# 搜寻客人窗体
 */
class SearchCustomerDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SearchCustomerDialog(QWidget *parent = nullptr);
    QStringList customers() const;

private slots:
    void onConfirm();

private:
    QTextEdit *m_customerEdit;
};
