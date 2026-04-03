#pragma once
#include <QDialog>

class ElaLineEdit;

/**
 * 手工条码对话框 - 对应原 C# 手工条码窗体
 */
class ManualBarcodeDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ManualBarcodeDialog(QWidget *parent = nullptr);

private slots:
    void onConfirm();

private:
    ElaLineEdit *m_barcodeEdit;
};
