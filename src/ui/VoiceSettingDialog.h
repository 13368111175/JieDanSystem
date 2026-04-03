#pragma once
#include <QDialog>

class ElaLineEdit;

/**
 * 语音播报设置对话框 - 对应原 C# 语音播报窗体
 */
class VoiceSettingDialog : public QDialog
{
    Q_OBJECT
public:
    explicit VoiceSettingDialog(QWidget *parent = nullptr);

private slots:
    void onTest();
    void onSave();

private:
    ElaLineEdit *m_rateEdit;
    ElaLineEdit *m_testEdit;
};
