#include "frequencyconfigpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

namespace NI {

FrequencyConfigPage::FrequencyConfigPage(QWidget* parent)
    : QWizardPage(parent), m_sweepTypeGroup(new QButtonGroup(this)) {

    setTitle("Step 2: Configure Frequency Sweep");
    setSubTitle("Set the frequency range and number of sweep points.");

    setupUi();
}

void FrequencyConfigPage::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);

    auto* freqGroup = new QGroupBox("Frequency Configuration");
    auto* freqLayout = new QGridLayout();

    freqLayout->addWidget(new QLabel("Start Frequency:"), 0, 0);
    m_startFreqSpin = new QDoubleSpinBox();
    m_startFreqSpin->setRange(0.001, 50.0);
    m_startFreqSpin->setValue(1.0);
    m_startFreqSpin->setSuffix(" GHz");
    m_startFreqSpin->setDecimals(3);
    connect(m_startFreqSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &FrequencyConfigPage::onFrequencyChanged);
    freqLayout->addWidget(m_startFreqSpin, 0, 1);

    freqLayout->addWidget(new QLabel("Stop Frequency:"), 1, 0);
    m_stopFreqSpin = new QDoubleSpinBox();
    m_stopFreqSpin->setRange(0.001, 50.0);
    m_stopFreqSpin->setValue(3.0);
    m_stopFreqSpin->setSuffix(" GHz");
    m_stopFreqSpin->setDecimals(3);
    connect(m_stopFreqSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &FrequencyConfigPage::onFrequencyChanged);
    freqLayout->addWidget(m_stopFreqSpin, 1, 1);

    freqLayout->addWidget(new QLabel("Span:"), 2, 0);
    m_spanSpin = new QDoubleSpinBox();
    m_spanSpin->setRange(0, 50.0);
    m_spanSpin->setSuffix(" GHz");
    m_spanSpin->setDecimals(3);
    m_spanSpin->setReadOnly(true);
    m_spanSpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    freqLayout->addWidget(m_spanSpin, 2, 1);

    freqLayout->addWidget(new QLabel("Number of Points:"), 3, 0);
    m_pointsSpin = new QSpinBox();
    m_pointsSpin->setRange(2, 100000);
    m_pointsSpin->setValue(1001);
    m_pointsSpin->setSingleStep(100);
    freqLayout->addWidget(m_pointsSpin, 3, 1);

    freqGroup->setLayout(freqLayout);
    mainLayout->addWidget(freqGroup);

    auto* sweepGroup = new QGroupBox("Sweep Type");
    auto* sweepLayout = new QHBoxLayout();

    m_linearRadio = new QRadioButton("Linear");
    m_logRadio = new QRadioButton("Logarithmic");
    m_logRadio->setChecked(true);

    m_sweepTypeGroup->addButton(m_linearRadio, 0);
    m_sweepTypeGroup->addButton(m_logRadio, 1);

    sweepLayout->addWidget(m_linearRadio);
    sweepLayout->addWidget(m_logRadio);
    sweepLayout->addStretch();

    sweepGroup->setLayout(sweepLayout);
    mainLayout->addWidget(sweepGroup);

    mainLayout->addStretch();

    registerField("startFreqGHz", m_startFreqSpin);
    registerField("stopFreqGHz", m_stopFreqSpin);
    registerField("numPoints", m_pointsSpin);
}

void FrequencyConfigPage::initializePage() {
    double span = m_stopFreqSpin->value() - m_startFreqSpin->value();
    m_spanSpin->setValue(span);
}

bool FrequencyConfigPage::validatePage() {
    if (m_startFreqSpin->value() >= m_stopFreqSpin->value()) {
        QMessageBox::warning(this, "Invalid Range",
                            "Start frequency must be less than stop frequency.");
        return false;
    }

    if (m_pointsSpin->value() < 2) {
        QMessageBox::warning(this, "Invalid Points",
                            "Number of points must be at least 2.");
        return false;
    }

    return true;
}

void FrequencyConfigPage::onFrequencyChanged() {
    double span = m_stopFreqSpin->value() - m_startFreqSpin->value();
    m_spanSpin->setValue(span);
}

} // namespace NI
