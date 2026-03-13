#include "frequencyconfigpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

#include "ui_frequencyconfigpage.h"

namespace NI {

FrequencyConfigPage::FrequencyConfigPage(QWidget* parent)
    : QWizardPage(parent), ui(new Ui::FrequencyConfigPage) {

    ui->setupUi(this);

    // Initial Span Setup
    updateSpan();

    // Connect spin boxes to update span
    connect(ui->startFreqSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &FrequencyConfigPage::updateSpan);
    connect(ui->stopFreqSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &FrequencyConfigPage::updateSpan);

    // Register fields
    registerField("startFreq", ui->startFreqSpin);
    registerField("stopFreq", ui->stopFreqSpin);
    registerField("sweepPoints", ui->pointsSpin);
    registerField("isLogSweep", ui->logRadio);
}

FrequencyConfigPage::~FrequencyConfigPage() {
    delete ui;
}

void FrequencyConfigPage::initializePage() {
    // If we wanted to load defaults based on instrument, we would do it here
}

bool FrequencyConfigPage::validatePage() {
    if (ui->pointsSpin->value() < 2) {
        QMessageBox::warning(this, "Invalid Points",
                            "Number of points must be at least 2.");
        return false;
    }

    // The startFreq < stopFreq check is now handled by isComplete()
    // and the wizard's next button state.
    // However, for a final validation before proceeding, it's good to have a message box.
    if (ui->startFreqSpin->value() >= ui->stopFreqSpin->value()) {
        QMessageBox::warning(this, "Invalid Range",
                            "Start frequency must be less than stop frequency.");
        return false;
    }

    return true;
}

void FrequencyConfigPage::updateSpan() {
    // Update span display if there is one
    if (ui->spanSpin) {
        double span = ui->stopFreqSpin->value() - ui->startFreqSpin->value();
        ui->spanSpin->setValue(span);
    }
}

bool FrequencyConfigPage::isComplete() const {
    return ui->startFreqSpin->value() < ui->stopFreqSpin->value();
}

} // namespace NI
