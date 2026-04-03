#pragma once
#include <QDialog>
#include <QTableWidget>
#include <QList>
#include "common/DataModels.h"

class QTextEdit;

/**
 * 统计分类对话框 - 对应原 C# 统计分类窗体
 */
class StatisticsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit StatisticsDialog(QTableWidget *sourceTable, QWidget *parent = nullptr);

private slots:
    void onRefresh();
    void onSummary();

private:
    QTableWidget *m_sourceTable;
    QTextEdit *m_displayEdit;
};
