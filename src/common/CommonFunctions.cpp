#include "CommonFunctions.h"
#include "GlobalVars.h"
#include "PlatformHelper.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDate>
#include <QTextEdit>
#include <QRegularExpression>
#include <QFileDialog>
#include <QMessageBox>
#include <QCoreApplication>
#include <QMutex>
#ifdef HAS_TEXT_TO_SPEECH
#include <QTextToSpeech>
#endif
#include <QtConcurrent>

#ifdef HAS_QXLSX
#include <xlsxdocument.h>
#endif

// ==================== 日志相关 ====================
static QMutex s_logMutex;
static QFile *s_logFile = nullptr;
static QTextStream *s_logStream = nullptr;
static QDate s_logDate;
static QString s_logDir;
static QTextEdit *s_logWidget = nullptr;

static void openLogFile(const QDate &date)
{
    QString dirPath = s_logDir;
    QDir().mkpath(dirPath);

    QString fileName = date.toString("yyyy-MM-dd") + ".log";
    QString fullPath = QDir(dirPath).filePath(fileName);

    delete s_logStream;
    s_logStream = nullptr;
    if (s_logFile)
    {
        s_logFile->close();
        delete s_logFile;
    }

    s_logFile = new QFile(fullPath);
    if (s_logFile->open(QIODevice::Append | QIODevice::Text))
    {
        s_logStream = new QTextStream(s_logFile);
    }
}

static void cleanOldLogs(int keepDays)
{
    QDir dir(s_logDir);
    QDate cutoff = QDate::currentDate().addDays(-keepDays);
    for (const QFileInfo &fi : dir.entryInfoList({"*.log"}, QDir::Files))
    {
        QDate fileDate = QDate::fromString(fi.baseName(), "yyyy-MM-dd");
        if (fileDate.isValid() && fileDate < cutoff)
        {
            QFile::remove(fi.absoluteFilePath());
        }
    }
}

void CommonFunctions::initLog()
{
    QMutexLocker lock(&s_logMutex);
    s_logDir = PlatformHelper::getLogDirPath();
    QDir().mkpath(s_logDir);
    s_logDate = QDate::currentDate();
    openLogFile(s_logDate);
    cleanOldLogs(30);
}

void CommonFunctions::closeLog()
{
    QMutexLocker lock(&s_logMutex);
    if (s_logStream)
    {
        s_logStream->flush();
        delete s_logStream;
        s_logStream = nullptr;
    }
    if (s_logFile)
    {
        s_logFile->close();
        delete s_logFile;
        s_logFile = nullptr;
    }
}

void CommonFunctions::setLogWidget(QTextEdit *widget)
{
    s_logWidget = widget;
}

void CommonFunctions::printLog(const QString &content)
{
    {
        QMutexLocker lock(&s_logMutex);
        QDate today = QDate::currentDate();
        if (today != s_logDate)
        {
            s_logDate = today;
            openLogFile(today);
        }
        if (s_logStream)
        {
            *s_logStream << QDateTime::currentDateTime().toString("MM-dd HH:mm:ss ")
                         << content << "\n";
            s_logStream->flush();
        }
    }

    if (s_logWidget)
    {
        // 线程安全追加
        QMetaObject::invokeMethod(s_logWidget, [content]()
                                  {
            if (s_logWidget) {
                s_logWidget->append(content);
            } }, Qt::QueuedConnection);
    }
}

void CommonFunctions::clearLog()
{
    if (s_logWidget)
    {
        QMetaObject::invokeMethod(s_logWidget, []()
                                  { if(s_logWidget) s_logWidget->clear(); }, Qt::QueuedConnection);
    }
}

// ==================== 语音播报 ====================
void CommonFunctions::speak(const QString &content)
{
#ifdef HAS_TEXT_TO_SPEECH
    QtConcurrent::run([content]()
                      {
        QTextToSpeech tts;
        tts.setVolume(1.0);
        tts.setRate(GlobalVars::播放语速 / 10.0);
        tts.say(content);
        // 等待说完
        QEventLoop loop;
        QObject::connect(&tts, &QTextToSpeech::stateChanged, [&](QTextToSpeech::State state) {
            if (state == QTextToSpeech::Ready) loop.quit();
        });
        QTimer::singleShot(10000, &loop, &QEventLoop::quit);
        loop.exec(); });
#else
    Q_UNUSED(content);
#endif
}

// ==================== 喊单解析 ====================
int CommonFunctions::extractAmount(const QString &喊单)
{
    // =数字
    static QRegularExpression reEqual(R"(=\s*(\d+))");
    QRegularExpressionMatch m = reEqual.match(喊单);
    if (m.hasMatch())
        return m.captured(1).toInt();

    // 数字+
    static QRegularExpression rePlus(R"((\d+)\+)");
    m = rePlus.match(喊单);
    if (m.hasMatch())
        return m.captured(1).toInt();

    // 取最大数字
    static QRegularExpression reNum(R"(\d+)");
    auto it = reNum.globalMatch(喊单);
    int maxVal = 0;
    while (it.hasNext())
    {
        int v = it.next().captured(0).toInt();
        if (v > maxVal)
            maxVal = v;
    }
    return maxVal;
}

int CommonFunctions::extractQuantity(const QString &喊单)
{
    static QRegularExpression reQty(R"(\+(\d+))");
    QRegularExpressionMatch m = reQty.match(喊单);
    if (m.hasMatch())
    {
        int n = m.captured(1).toInt();
        return (n > 0) ? n : 1;
    }
    return 1;
}

// ==================== 导出 ====================
void CommonFunctions::exportToExcel(QTableWidget *table, const QString &defaultName,
                                    const QString &numericColumns)
{
    QString filePath = QFileDialog::getSaveFileName(
        table->window(),
        QStringLiteral("导出文件"),
        defaultName + ".xlsx",
        QStringLiteral("Excel Files (*.xlsx);;CSV Files (*.csv)"));
    if (filePath.isEmpty())
        return;

    if (QFile::exists(filePath))
    {
        if (QMessageBox::question(table->window(), QStringLiteral("文件已存在"),
                                  QStringLiteral("文件已存在，是否覆盖？")) != QMessageBox::Yes)
        {
            return;
        }
    }

    QSet<QString> numCols;
    for (const QString &s : numericColumns.split(",", Qt::SkipEmptyParts))
        numCols.insert(s.trimmed());

#ifdef HAS_QXLSX
    // 使用 QXlsx 导出
    QXlsx::Document xlsx;
    for (int c = 0; c < table->columnCount(); ++c)
    {
        auto *header = table->horizontalHeaderItem(c);
        if (header)
            xlsx.write(1, c + 1, header->text());
    }
    for (int r = 0; r < table->rowCount(); ++r)
    {
        for (int c = 0; c < table->columnCount(); ++c)
        {
            auto *item = table->item(r, c);
            QString text = item ? item->text() : "";
            auto *header = table->horizontalHeaderItem(c);
            if (header && numCols.contains(header->text()))
            {
                xlsx.write(r + 2, c + 1, text.toDouble());
            }
            else
            {
                xlsx.write(r + 2, c + 1, text);
            }
        }
    }
    if (xlsx.saveAs(filePath))
    {
        QMessageBox::information(table->window(), QString(), QStringLiteral("数据已成功导出！"));
    }
    else
    {
        QMessageBox::critical(table->window(), QStringLiteral("错误"), QStringLiteral("导出失败"));
    }
#else
    // CSV 回退
    if (!filePath.endsWith(".csv", Qt::CaseInsensitive))
        filePath.replace(".xlsx", ".csv");
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::critical(table->window(), QStringLiteral("错误"),
                              QStringLiteral("无法打开文件: ") + file.errorString());
        return;
    }
    QTextStream out(&file);
    // Qt6 默认使用 UTF-8
    out << "\xEF\xBB\xBF"; // BOM
    // 表头
    QStringList headers;
    for (int c = 0; c < table->columnCount(); ++c)
    {
        auto *h = table->horizontalHeaderItem(c);
        headers << (h ? h->text() : QString());
    }
    out << headers.join(",") << "\n";
    // 数据行
    for (int r = 0; r < table->rowCount(); ++r)
    {
        QStringList row;
        for (int c = 0; c < table->columnCount(); ++c)
        {
            auto *item = table->item(r, c);
            QString text = item ? item->text() : "";
            // CSV 转义
            if (text.contains(',') || text.contains('"') || text.contains('\n'))
            {
                text.replace("\"", "\"\"");
                text = "\"" + text + "\"";
            }
            row << text;
        }
        out << row.join(",") << "\n";
    }
    file.close();
    QMessageBox::information(table->window(), QString(), QStringLiteral("数据已成功导出！"));
#endif
}
