#pragma once
#include <QDialog>

class ElaLineEdit;
class ElaPushButton;
class ElaText;

/**
 * 编辑信息对话框 - 对应原 C# 编辑信息窗体
 * 用于 "编辑明细" 和 "手工新增"
 */
class EditInfoDialog : public QDialog
{
    Q_OBJECT
public:
    explicit EditInfoDialog(const QString &title, QWidget *parent = nullptr);

    // 设置字段
    void setCustomer(const QString &v);
    void setCode(const QString &v);
    void setShoutOrder(const QString &v);
    void setProductName(const QString &v);
    void setDate(const QString &v);
    void setQuantity(const QString &v);
    void setAmount(const QString &v);
    void setAnchor(const QString &v);

    // 获取字段
    QString customer() const;
    QString code() const;
    QString shoutOrder() const;
    QString productName() const;
    QString date() const;
    QString quantity() const;
    QString amount() const;
    QString anchor() const;

private slots:
    void onConfirm();

private:
    QString m_title;
    ElaLineEdit *m_customerEdit;
    ElaLineEdit *m_codeEdit;
    ElaLineEdit *m_shoutEdit;
    ElaLineEdit *m_nameEdit;
    ElaLineEdit *m_dateEdit;
    ElaLineEdit *m_qtyEdit;
    ElaLineEdit *m_amtEdit;
    ElaLineEdit *m_anchorEdit;
};
