#pragma once
#include <QString>

/**
 * 平台辅助类 - 处理跨平台差异
 * 自动检测并适配 Windows 和 macOS 平台特性
 */
class PlatformHelper
{
public:
    /**
     * 获取当前平台名称
     * @return "Windows", "macOS", 或其他平台名称
     */
    static QString getPlatformName();

    /**
     * 获取配置文件路径
     * Windows: 应用程序目录下的 config.ini
     * macOS: 应用程序目录下的 config.ini (Bundle 内) 或用户配置目录
     */
    static QString getConfigFilePath();

    /**
     * 获取日志目录路径
     * Windows: 应用程序目录下的 log 文件夹
     * macOS: 用户 Library/Application Support 或应用程序目录
     */
    static QString getLogDirPath();

    /**
     * 路径分隔符
     * Windows: \
     * macOS: /
     */
    static QChar getPathSeparator();

    /**
     * 检查是否为 Windows 平台
     */
    static bool isWindows();

    /**
     * 检查是否为 macOS 平台
     */
    static bool isMacOS();

private:
    PlatformHelper() = delete;
};
