#include "PlatformHelper.h"
#include <QSysInfo>
#include <QStandardPaths>
#include <QDir>
#include <QCoreApplication>
#include <QApplication>

QString PlatformHelper::getPlatformName()
{
#ifdef Q_OS_WIN
    return "Windows";
#elif defined(Q_OS_MAC)
    return "macOS";
#elif defined(Q_OS_LINUX)
    return "Linux";
#else
    return "Unknown";
#endif
}

bool PlatformHelper::isWindows()
{
#ifdef Q_OS_WIN
    return true;
#else
    return false;
#endif
}

bool PlatformHelper::isMacOS()
{
#ifdef Q_OS_MAC
    return true;
#else
    return false;
#endif
}

QChar PlatformHelper::getPathSeparator()
{
#ifdef Q_OS_WIN
    return '\\';
#else
    return '/';
#endif
}

QString PlatformHelper::getConfigFilePath()
{
#ifdef Q_OS_MAC
    // macOS: 优先使用应用程序目录，如果是 .app Bundle 则使用外部目录
    QString appDir = QCoreApplication::applicationDirPath();
    
    // 如果在 Bundle 内，配置文件放在 Bundle 外部（用户目录）
    if (appDir.contains(".app/Contents/MacOS"))
    {
        // 获取 .app 的同级目录或用户配置目录
        QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
        QDir().mkpath(configDir);
        return QDir(configDir).filePath("config.ini");
    }
    
    // 否则直接放在应用程序目录
    return QDir(appDir).filePath("config.ini");
#else
    // Windows: 应用程序目录下
    return QDir(QCoreApplication::applicationDirPath()).filePath("config.ini");
#endif
}

QString PlatformHelper::getLogDirPath()
{
#ifdef Q_OS_MAC
    // macOS: 优先使用应用程序目录，如果是 .app Bundle 则使用用户数据目录
    QString appDir = QCoreApplication::applicationDirPath();
    
    // 如果在 Bundle 内
    if (appDir.contains(".app/Contents/MacOS"))
    {
        QString logDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(logDir);
        return QDir(logDir).filePath("log");
    }
    
    // 否则直接放在应用程序目录
    return QDir(appDir).filePath("log");
#else
    // Windows: 应用程序目录下的 log 文件夹
    return QDir(QCoreApplication::applicationDirPath()).filePath("log");
#endif
}
