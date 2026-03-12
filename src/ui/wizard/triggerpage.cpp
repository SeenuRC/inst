#include "triggerpage.h"
#include <QVBoxLayout>

namespace NI {

TriggerPage::TriggerPage(QWidget* parent)
    : QWizardPage(parent) {

    setTitle("Step 5: Trigger Configuration");
    setSubTitle("Configure trigger mode and level.");

    auto* mainLayout = new QVBoxLayout(this);

    auto* trigGroup = new QGroupBox("Trigger Settings");
    auto* trigLayout = new QGridLayout();

    trigLayout->addWidget(new QLabel("Trigger Mode:"), 0, 0);
    m_triggerModeCombo = new QComboBox();
    m_triggerModeCombo->addItem("Free Run", "FREE");
    m_triggerModeCombo->addItem("Immediate", "IMM");
    m_triggerModeCombo->addItem("External", "EXT");
    m_triggerModeCombo->setCurrentIndex(0);
    trigLayout->addWidget(m_triggerModeCombo, 0, 1);

    trigLayout->addWidget(new QLabel("Trigger Level:"), 1, 0);
    m_triggerLevelSpin = new QDoubleSpinBox();
    m_triggerLevelSpin->setRange(-100, 50);
    m_triggerLevelSpin->setValue(-20.0);
    m_triggerLevelSpin->setSuffix(" dBm");
    trigLayout->addWidget(m_triggerLevelSpin, 1, 1);

    trigGroup->setLayout(trigLayout);
    mainLayout->addWidget(trigGroup);
    mainLayout->addStretch();

    registerField("triggerMode", m_triggerModeCombo);
    registerField("triggerLevel", m_triggerLevelSpin);
}

void TriggerPage::initializePage() {
}

} // namespace NI
