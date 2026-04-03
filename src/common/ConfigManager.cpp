#include "ConfigManager.h"
#include "PlatformHelper.h"
#include <QCoreApplication>
#include <QSysInfo>
#include <QCryptographicHash>
#include <QNetworkInterface>
#include <QStandardPaths>
#include <QDir>

ConfigManager &ConfigManager::instance()
{
    static ConfigManager inst;
    return inst;
}

ConfigManager::ConfigManager()
    : m_settings(PlatformHelper::getConfigFilePath(),
                 QSettings::IniFormat)
{
    // Qt6 默认使用 UTF-8, 无需额外设置
}

// ---------- 字符串 ----------
void ConfigManager::saveStr(const QString &key, const QString &value)
{
    m_settings.setValue(key, value);
    m_settings.sync();
}

QString ConfigManager::readStr(const QString &key, const QString &defaultVal)
{
    return m_settings.value(key, defaultVal).toString();
}

// ---------- 整数 ----------
void ConfigManager::saveInt(const QString &key, int value)
{
    m_settings.setValue(key, value);
    m_settings.sync();
}

int ConfigManager::readInt(const QString &key, int defaultVal)
{
    return m_settings.value(key, defaultVal).toInt();
}

// ---------- 布尔 ----------
void ConfigManager::saveBool(const QString &key, bool value)
{
    m_settings.setValue(key, value);
    m_settings.sync();
}

bool ConfigManager::readBool(const QString &key, bool defaultVal)
{
    return m_settings.value(key, defaultVal).toBool();
}

// ---------- 小数 ----------
void ConfigManager::saveDecimal(const QString &key, double value)
{
    m_settings.setValue(key, value);
    m_settings.sync();
}

double ConfigManager::readDecimal(const QString &key, double defaultVal)
{
    return m_settings.value(key, defaultVal).toDouble();
}

// ---------- 整数数组 ----------
void ConfigManager::saveIntArray(const QString &key, const QList<int> &value)
{
    QStringList sl;
    for (int v : value)
        sl << QString::number(v);
    m_settings.setValue(key, sl.join(","));
    m_settings.sync();
}

QList<int> ConfigManager::readIntArray(const QString &key, const QList<int> &defaultVal)
{
    QString raw = m_settings.value(key).toString();
    if (raw.isEmpty())
        return defaultVal;
    QList<int> result;
    for (const QString &s : raw.split(",", Qt::SkipEmptyParts))
    {
        bool ok = false;
        int v = s.toInt(&ok);
        if (ok)
            result << v;
    }
    return result.isEmpty() ? defaultVal : result;
}

// ---------- 机器码 ----------
QString ConfigManager::getMachineId()
{
    // 基于主机名 + MAC 地址生成稳定机器码
    QString raw = QSysInfo::machineHostName();
    for (const QNetworkInterface &iface : QNetworkInterface::allInterfaces())
    {
        if (iface.flags().testFlag(QNetworkInterface::IsUp) &&
            !iface.flags().testFlag(QNetworkInterface::IsLoopBack) &&
            !iface.hardwareAddress().isEmpty())
        {
            raw += iface.hardwareAddress();
            break;
        }
    }
    QByteArray hash = QCryptographicHash::hash(raw.toUtf8(), QCryptographicHash::Md5);
    return QString(hash.toHex()).toUpper();
}
