#pragma once
#include <QString>
#include "DataModels.h"

/**
 * 网络查询 - 对应原 C# 网络查询类
 */
class NetworkQuery
{
public:
    static NetworkQuery &instance();

    void setLoginAccount(const QString &account);

    // 查询条码 (同步)
    BarcodeResult *queryBarcode(const QString &barcode);

    // 登入验证 (同步) - 返回 true 表示成功
    struct LoginResult
    {
        bool success = false;
        QString stat;
        QString list;
        QString time;
        QString name;
        QString addr;
        int count = 0;
    };
    LoginResult login(const QString &type, const QString &account,
                      const QString &password, const QString &machineId,
                      const QString &remark);

private:
    NetworkQuery() = default;
    QString m_loginAccount;
};
