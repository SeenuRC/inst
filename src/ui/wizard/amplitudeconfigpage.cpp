#include "amplitudeconfigpage.h"
#include <QVBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include "ui_amplitudeconfigpage.h"

namespace NI {

AmplitudeConfigPage::AmplitudeConfigPage(QWidget* parent)
    : QWizardPage(parent), ui(new Ui::AmplitudeConfigPage) {

    ui->setupUi(this);

    setTitle("Step 3: Configure Amplitude");
    setSubTitle("Set reference level, attenuation, and scale per division.");

    // Register fields
    registerField("refLevel", ui->refLevelSpin);
    registerField("attenuation", ui->attenuationSpin);
    registerField("scalePerDiv", ui->scaleDivSpin);
}

AmplitudeConfigPage::~AmplitudeConfigPage() {
    delete ui;
}

void AmplitudeConfigPage::initializePage() {
    // Load defaults if needed
}

} // namespace NI
