#include "amplitudeconfigpage.h"
#include <QVBoxLayout>

namespace NI {

AmplitudeConfigPage::AmplitudeConfigPage(QWidget* parent)
    : QWizardPage(parent) {

    setTitle("Step 3: Configure Amplitude");
    setSubTitle("Set reference level, attenuation, and scale per division.");

    auto* mainLayout = new QVBoxLayout(this);

    auto* ampGroup = new QGroupBox("Amplitude Settings");
    auto* ampLayout = new QGridLayout();

    ampLayout->addWidget(new QLabel("Reference Level:"), 0, 0);
    m_refLevelSpin = new QDoubleSpinBox();
    m_refLevelSpin->setRange(-100, 50);
    m_refLevelSpin->setValue(0.0);
    m_refLevelSpin->setSuffix(" dBm");
    ampLayout->addWidget(m_refLevelSpin, 0, 1);

    ampLayout->addWidget(new QLabel("Attenuation:"), 1, 0);
    m_attenuationSpin = new QDoubleSpinBox();
    m_attenuationSpin->setRange(0, 70);
    m_attenuationSpin->setValue(10.0);
    m_attenuationSpin->setSuffix(" dB");
    m_attenuationSpin->setSingleStep(5);
    ampLayout->addWidget(m_attenuationSpin, 1, 1);

    ampLayout->addWidget(new QLabel("Scale per Division:"), 2, 0);
    m_scaleSpin = new QDoubleSpinBox();
    m_scaleSpin->setRange(1, 20);
    m_scaleSpin->setValue(10.0);
    m_scaleSpin->setSuffix(" dB");
    m_scaleSpin->setSingleStep(1);
    ampLayout->addWidget(m_scaleSpin, 2, 1);

    ampGroup->setLayout(ampLayout);
    mainLayout->addWidget(ampGroup);
    mainLayout->addStretch();

    registerField("refLevel", m_refLevelSpin);
    registerField("attenuation", m_attenuationSpin);
    registerField("scalePerDiv", m_scaleSpin);
}

void AmplitudeConfigPage::initializePage() {
}

} // namespace NI
