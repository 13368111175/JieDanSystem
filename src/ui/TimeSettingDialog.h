#pragma once
#include <QDialog>

class ElaLineEdit;
class ElaCheckBox;

/**
 * 时间设置对话框 - 对应原 C# 时间设置窗体
 */
class TimeSettingDialog : public QDialog
{
    Q_OBJECT
public:
    explicit TimeSettingDialog(QWidget *parent = nullptr);

private slots:
    void onSave();

private:
    ElaLineEdit *m_searchWaitEdit;
    ElaLineEdit *m_judgeWaitEdit;
    ElaLineEdit *m_defaultWaitEdit;
    ElaCheckBox *m_restoreChatCheck;
};
