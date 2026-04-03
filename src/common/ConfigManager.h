#pragma once
#include <QString>
#include <QSettings>

/**
 * 配置保存 - 对应原 C# 配置保存类
 * 使用 QSettings 持久化配置
 */
class ConfigManager
{
public:
    static ConfigManager &instance();

    // 字符串
    void saveStr(const QString &key, const QString &value);
    QString readStr(const QString &key, const QString &defaultVal = QString());

    // 整数
    void saveInt(const QString &key, int value);
    int readInt(const QString &key, int defaultVal = 0);

    // 布尔
    void saveBool(const QString &key, bool value);
    bool readBool(const QString &key, bool defaultVal = false);

    // 小数
    void saveDecimal(const QString &key, double value);
    double readDecimal(const QString &key, double defaultVal = 0.0);

    // 整数数组 (列宽等)
    void saveIntArray(const QString &key, const QList<int> &value);
    QList<int> readIntArray(const QString &key, const QList<int> &defaultVal = {});

    // 机器码
    static QString getMachineId();

    // 软件名称
    static constexpr const char *软件名称 = "直播打单Lite*";

private:
    ConfigManager();
    ~ConfigManager() = default;
    QSettings m_settings;
};
