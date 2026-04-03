#include "LoginDialog.h"
#include "MainWindow.h"
#include "common/ConfigManager.h"
#include "common/NetworkQuery.h"
#include "common/CommonFunctions.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QApplication>
#include "ElaLineEdit.h"
#include "ElaPushButton.h"
#include "ElaText.h"

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("系统登入"));
    setFixedSize(380, 230);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto *layout = new QVBoxLayout(this);
    layout->setSpacing(12);
    layout->setContentsMargins(24, 20, 24, 20);

    // 账号行
    auto *accRow = new QHBoxLayout;
    auto *accLabel = new ElaText(QStringLiteral("账号"), this);
    accLabel->setTextPixelSize(15);
    m_accountEdit = new ElaLineEdit(this);
    m_accountEdit->setFixedHeight(36);
    accRow->addWidget(accLabel);
    accRow->addWidget(m_accountEdit, 1);
    layout->addLayout(accRow);

    // 密码行
    auto *pwdRow = new QHBoxLayout;
    auto *pwdLabel = new ElaText(QStringLiteral("密码"), this);
    pwdLabel->setTextPixelSize(15);
    m_passwordEdit = new ElaLineEdit(this);
    m_passwordEdit->setFixedHeight(36);
    // 密码明文显示，不使用星号隐藏
    // m_passwordEdit->setEchoMode(QLineEdit::Password);
    pwdRow->addWidget(pwdLabel);
    pwdRow->addWidget(m_passwordEdit, 1);
    layout->addLayout(pwdRow);

    layout->addSpacing(8);

    // 登入按钮
    auto *btnRow = new QHBoxLayout;
    btnRow->addStretch();
    m_loginBtn = new ElaPushButton(QStringLiteral("登入"), this);
    m_loginBtn->setFixedSize(120, 40);
    btnRow->addWidget(m_loginBtn);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    layout->addStretch();

    connect(m_loginBtn, &ElaPushButton::clicked, this, &LoginDialog::onLoginClicked);

    // 加载保存的账号密码
    m_accountEdit->setText(ConfigManager::instance().readStr("account"));
    m_passwordEdit->setText(ConfigManager::instance().readStr("password"));
}

void LoginDialog::onLoginClicked()
{
    QString account = m_accountEdit->text().trimmed();
    QString password = m_passwordEdit->text().trimmed();

    if (account.isEmpty() || password.isEmpty())
    {
        QMessageBox::warning(this, QString(), QStringLiteral("账号密码不能为空"));
        return;
    }

    QString machineId = ConfigManager::getMachineId();
    if (machineId.isEmpty())
    {
        QMessageBox::warning(this, QString(), QStringLiteral("生成机器码错误"));
        return;
    }

    // 保存
    ConfigManager::instance().saveStr("account", account);
    ConfigManager::instance().saveStr("password", password);

    // 网络登入
    auto result = NetworkQuery::instance().login(
        QStringLiteral("登入"), account, password, machineId, m_softwareName);

    if (result.success)
    {
        // 提取登入账号
        QString loginAccount = account;
        int idx = account.indexOf('-');
        if (idx > 0)
            loginAccount = account.left(idx);
        NetworkQuery::instance().setLoginAccount(loginAccount);

        this->hide();

        // 打开主窗口
        auto *mainWin = new MainWindow();
        mainWin->show();

        accept();
        return;
    }

    QMessageBox::warning(this, QString(), QStringLiteral("登入失败"));
    if (++m_failCount >= 3)
    {
        QApplication::quit();
    }
}
