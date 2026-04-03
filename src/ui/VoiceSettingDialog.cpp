#include "VoiceSettingDialog.h"
#include "common/GlobalVars.h"
#include "common/ConfigManager.h"
#include "common/CommonFunctions.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "ElaLineEdit.h"
#include "ElaPushButton.h"
#include "ElaText.h"

VoiceSettingDialog::VoiceSettingDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("语音播报"));
    setFixedSize(350, 200);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto *layout = new QVBoxLayout(this);
    layout->setSpacing(10);
    layout->setContentsMargins(16, 12, 16, 12);

    // 语速行
    auto *rateRow = new QHBoxLayout;
    auto *rateLabel = new ElaText(QStringLiteral("语速"), this);
    rateLabel->setTextPixelSize(14);
    m_rateEdit = new ElaLineEdit(this);
    m_rateEdit->setFixedHeight(32);
    m_rateEdit->setText(QString::number(ConfigManager::instance().readInt("voiceRate", 4)));
    rateRow->addWidget(rateLabel);
    rateRow->addWidget(m_rateEdit, 1);
    layout->addLayout(rateRow);

    // 测试文本行
    auto *testRow = new QHBoxLayout;
    auto *testLabel = new ElaText(QStringLiteral("测试"), this);
    testLabel->setTextPixelSize(14);
    m_testEdit = new ElaLineEdit(this);
    m_testEdit->setFixedHeight(32);
    m_testEdit->setText(QStringLiteral("测试语音播报"));
    testRow->addWidget(testLabel);
    testRow->addWidget(m_testEdit, 1);
    layout->addLayout(testRow);

    // 按钮
    auto *btnRow = new QHBoxLayout;
    auto *testBtn = new ElaPushButton(QStringLiteral("测试"), this);
    auto *saveBtn = new ElaPushButton(QStringLiteral("保存"), this);
    testBtn->setFixedSize(80, 32);
    saveBtn->setFixedSize(80, 32);
    btnRow->addStretch();
    btnRow->addWidget(testBtn);
    btnRow->addWidget(saveBtn);
    btnRow->addStretch();
    layout->addLayout(btnRow);

    layout->addStretch();

    connect(testBtn, &ElaPushButton::clicked, this, &VoiceSettingDialog::onTest);
    connect(saveBtn, &ElaPushButton::clicked, this, &VoiceSettingDialog::onSave);
}

void VoiceSettingDialog::onTest()
{
    CommonFunctions::speak(m_testEdit->text());
}

void VoiceSettingDialog::onSave()
{
    int rate = m_rateEdit->text().toInt();
    GlobalVars::播放语速 = rate;
    ConfigManager::instance().saveInt("voiceRate", rate);
    accept();
}
