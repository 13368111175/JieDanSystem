#pragma once
#include <QDialog>
#include <QStringList>

class ElaLineEdit;
class QTextEdit;
class ElaCheckBox;

/**
 * 罐头窗体 - 对应原 C# 罐头窗体
 * 发送前设置罐头信息、链接关键字、客人列表等
 */
class CannedMsgDialog : public QDialog
{
    Q_OBJECT
public:
    explicit CannedMsgDialog(const QStringList &customers, QWidget *parent = nullptr);

    QString cannedMessage() const;
    QString linkKeyword() const;
    QStringList customerList() const;
    bool lockChat() const;

private slots:
    void onConfirm();

private:
    ElaLineEdit *m_linkKeyEdit;
    QTextEdit *m_cannedEdit;
    QTextEdit *m_customerEdit;
    ElaCheckBox *m_lockCheck;
    QStringList m_customers;
};
