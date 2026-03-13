#include "resolutionpage.h"
#include <QVBoxLayout>
#include "ui_resolutionpage.h"

namespace NI {

ResolutionPage::ResolutionPage(QWidget* parent)
    : QWizardPage(parent), ui(new Ui::ResolutionPage) {

    ui->setupUi(this);

    setTitle("Step 4: Configure Resolution");
    setSubTitle("Set RBW, VBW, and detector type.");

    // Register fields
    registerField("rbwKHz", ui->rbwSpin);
    registerField("vbwKHz", ui->vbwSpin);
    registerField("detectorType", ui->detectorCombo);
}

ResolutionPage::~ResolutionPage() {
    delete ui;
}

void ResolutionPage::initializePage() {
    // Load defaults if needed
}

} // namespace NI
