#include "triggerpage.h"
#include <QVBoxLayout>
#include "ui_triggerpage.h"

namespace NI {

TriggerPage::TriggerPage(QWidget* parent)
    : QWizardPage(parent), ui(new Ui::TriggerPage) {

    ui->setupUi(this);

    setTitle("Step 5: Configure Trigger");
    setSubTitle("Set trigger mode and level.");

    // Register fields
    registerField("triggerMode", ui->triggerModeCombo);
    registerField("triggerLevel", ui->triggerLevelSpin);
}

TriggerPage::~TriggerPage() {
    delete ui;
}

void TriggerPage::initializePage() {
    // Load defaults if needed
}

} // namespace NI
