#include <QApplication>
#include <QSharedMemory>
#include <QMessageBox>
#include <QSysInfo>
#include "ElaApplication.h"
#include "common/CommonFunctions.h"
#include "common/Database.h"
#include "common/PlatformHelper.h"
#include "ui/LoginDialog.h"

int main(int argc, char *argv[])
{
    // 输出平台信息
    QString platform = PlatformHelper::getPlatformName();
    qDebug("启动平台: %s", qUtf8Printable(platform));
    qDebug("系统版本: %s", qUtf8Printable(QSysInfo::prettyProductName()));

    // AA_DontCreateNativeWidgetSiblings 需在 QApplication 创建前设置
    QApplication::setAttribute(Qt::AA_DontCreateNativeWidgetSiblings);

    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("结单系统"));
    app.setOrganizationName(QStringLiteral("ShopLive"));

    // 单实例检测
    QSharedMemory sharedMem("JieDanSystem_SingleInstance");
    if (!sharedMem.create(1))
    {
        QMessageBox::warning(nullptr, QStringLiteral("提示"),
                             QStringLiteral("程序已经在运行中，不能重复启动"));
        return 1;
    }

    // init() 内部调用 qApp->font()，必须在 QApplication 创建之后调用
    ElaApplication::getInstance()->init();

    // 初始化日志
    CommonFunctions::initLog();

    // 显示登入窗口
    LoginDialog loginDlg;
    if (loginDlg.exec() != QDialog::Accepted)
    {
        CommonFunctions::closeLog();
        return 0;
    }

    // 登入成功后进入主界面 (由 LoginDialog 处理)
    int ret = app.exec();

    CommonFunctions::closeLog();
    return ret;
}
