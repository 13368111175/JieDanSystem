#include "NetworkQuery.h"
#include "CommonFunctions.h"
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonObject>
#include <QEventLoop>
#include <QTimer>

static const QString BARCODE_SERVER = QStringLiteral("http://updateserver.shoplive.ink:8080");
static const QString LOGIN_SERVER = QStringLiteral("http://androidlogin.shoplive.ink:9003");

NetworkQuery &NetworkQuery::instance()
{
    static NetworkQuery inst;
    return inst;
}

void NetworkQuery::setLoginAccount(const QString &account)
{
    m_loginAccount = account;
}

BarcodeResult *NetworkQuery::queryBarcode(const QString &barcode)
{
    try
    {
        QNetworkAccessManager mgr;
        QUrl url(BARCODE_SERVER + "/");
        QUrlQuery params;
        params.addQueryItem("logn", m_loginAccount);
        params.addQueryItem("code", barcode);
        url.setQuery(params);

        QNetworkRequest req(url);
        req.setTransferTimeout(10000);
        QNetworkReply *reply = mgr.get(req);

        QEventLoop loop;
        QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
        QTimer::singleShot(15000, &loop, &QEventLoop::quit);
        loop.exec();

        if (reply->error() != QNetworkReply::NoError)
        {
            CommonFunctions::printLog(QStringLiteral("查询条码网络错误:") + reply->errorString());
            reply->deleteLater();
            return nullptr;
        }

        QByteArray data = reply->readAll();
        reply->deleteLater();

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isNull() || !doc.isObject())
            return nullptr;
        QJsonObject obj = doc.object();

        auto *result = new BarcodeResult;
        result->logn = obj["Logn"].toString();
        result->code = obj["code"].toString();
        result->live = obj["live"].toString();
        result->mess = obj["mess"].toString();
        result->nume = obj["nume"].toString();
        result->name = obj["Name"].toString();
        result->time = obj["time"].toString();
        result->user = obj["user"].toString();
        result->crea = obj["crea"].toString();
        result->upiu = false;
        return result;
    }
    catch (...)
    {
        CommonFunctions::printLog(QStringLiteral("查询条码异常"));
    }
    return nullptr;
}

NetworkQuery::LoginResult NetworkQuery::login(const QString &type,
                                              const QString &account,
                                              const QString &password,
                                              const QString &machineId,
                                              const QString &remark)
{
    LoginResult lr;
    try
    {
        QNetworkAccessManager mgr;
        QUrl url(LOGIN_SERVER + "/Login");
        QNetworkRequest req(url);
        req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        req.setTransferTimeout(10000);

        // 构建 JSON 请求体 (原版使用 msgpack，服务端通常也支持 JSON)
        QJsonObject body;
        body["類型"] = type;
        body["帳號"] = account;
        body["密碼"] = password;
        body["機碼"] = machineId;
        body["備註"] = remark;
        QByteArray jsonData = QJsonDocument(body).toJson(QJsonDocument::Compact);

        QNetworkReply *reply = mgr.post(req, jsonData);

        QEventLoop loop;
        QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
        QTimer::singleShot(15000, &loop, &QEventLoop::quit);
        loop.exec();

        if (reply->error() != QNetworkReply::NoError)
        {
            CommonFunctions::printLog(QStringLiteral("登入网络错误:") + reply->errorString());
            reply->deleteLater();
            return lr;
        }

        QByteArray data = reply->readAll();
        reply->deleteLater();

        // 尝试解析 JSON 响应
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (!doc.isNull() && doc.isObject())
        {
            QJsonObject obj = doc.object();
            lr.stat = obj["stat"].toString();
            lr.list = obj["list"].toString();
            lr.time = obj["time"].toString();
            lr.name = obj["name"].toString();
            lr.addr = obj["addr"].toString();
            lr.count = obj["count"].toInt();
            lr.success = (lr.stat == "true");
        }
    }
    catch (...)
    {
        CommonFunctions::printLog(QStringLiteral("登入异常"));
    }
    return lr;
}
