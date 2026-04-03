#pragma once
#include <QDialog>

class QTextEdit;

/**
 * 失败记录对话框 - 对应原 C# 失败记录窗体
 */
class FailRecordDialog : public QDialog
{
    Q_OBJECT
public:
    explicit FailRecordDialog(QWidget *parent = nullptr);

private slots:
    void onRefresh();
    void onClear();

private:
    QTextEdit *m_logEdit;
};
