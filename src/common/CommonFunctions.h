#pragma once
#include <QString>
#include <QTableWidget>
#include <functional>

class QTextEdit;

/**
 * 公共函数 - 对应原 C# 公共函数类
 */
class CommonFunctions
{
public:
    // 日志
    static void initLog();
    static void closeLog();
    static void printLog(const QString &content);
    static void clearLog();

    // 设置日志输出控件
    static void setLogWidget(QTextEdit *widget);

    // 语音播报
    static void speak(const QString &content);

    // 提取喊单信息
    static int extractAmount(const QString &喊单);
    static int extractQuantity(const QString &喊单);

    // 导出 Excel / CSV
    static void exportToExcel(QTableWidget *table, const QString &defaultName,
                              const QString &numericColumns);

private:
    CommonFunctions() = delete;
};
