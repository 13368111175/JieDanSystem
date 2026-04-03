#pragma once
#include <QDialog>

class ElaLineEdit;
class ElaPushButton;
class ElaText;

/**
 * 系统登入对话框 - 对应原 C# 系统登入窗体
 */
class LoginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit LoginDialog(QWidget *parent = nullptr);

private slots:
    void onLoginClicked();

private:
    ElaLineEdit *m_accountEdit;
    ElaLineEdit *m_passwordEdit;
    ElaPushButton *m_loginBtn;
    int m_failCount = 0;
    const QString m_softwareName = QStringLiteral("聊聊自动对单");
};
