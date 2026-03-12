#include "resolutionpage.h"
#include <QVBoxLayout>

namespace NI {

ResolutionPage::ResolutionPage(QWidget* parent)
    : QWizardPage(parent) {

    setTitle("Step 4: Resolution Bandwidth");
    setSubTitle("Set RBW, VBW, and detector type.");

    auto* mainLayout = new QVBoxLayout(this);

    auto* resGroup = new QGroupBox("Resolution Settings");
    auto* resLayout = new QGridLayout();

    resLayout->addWidget(new QLabel("Resolution Bandwidth:"), 0, 0);
    m_rbwSpin = new QDoubleSpinBox();
    m_rbwSpin->setRange(1, 10e6);
    m_rbwSpin->setValue(100.0);
    m_rbwSpin->setSuffix(" kHz");
    m_rbwSpin->setDecimals(1);
    resLayout->addWidget(m_rbwSpin, 0, 1);

    resLayout->addWidget(new QLabel("Video Bandwidth:"), 1, 0);
    m_vbwSpin = new QDoubleSpinBox();
    m_vbwSpin->setRange(1, 10e6);
    m_vbwSpin->setValue(100.0);
    m_vbwSpin->setSuffix(" kHz");
    m_vbwSpin->setDecimals(1);
    resLayout->addWidget(m_vbwSpin, 1, 1);

    resLayout->addWidget(new QLabel("Detector Type:"), 2, 0);
    m_detectorCombo = new QComboBox();
    m_detectorCombo->addItem("Normal", "NORMAL");
    m_detectorCombo->addItem("Positive", "POS");
    m_detectorCombo->addItem("Negative", "NEG");
    m_detectorCombo->addItem("Sample", "SAMP");
    m_detectorCombo->addItem("RMS", "RMS");
    m_detectorCombo->setCurrentIndex(0);
    resLayout->addWidget(m_detectorCombo, 2, 1);

    resGroup->setLayout(resLayout);
    mainLayout->addWidget(resGroup);
    mainLayout->addStretch();

    registerField("rbwKHz", m_rbwSpin);
    registerField("vbwKHz", m_vbwSpin);
    registerField("detectorType", m_detectorCombo);
}

void ResolutionPage::initializePage() {
}

} // namespace NI
