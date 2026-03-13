#include "exportpage.h"
#include "ui_exportpage.h"

namespace NI {

ExportPage::ExportPage(QWidget* parent)
    : QWizardPage(parent), ui(new Ui::ExportPage) {

    ui->setupUi(this);

    setTitle("Step 7: Export");
    setSubTitle("Export your measurement data.");

    connect(ui->exportButton, &QPushButton::clicked, this, &ExportPage::onExportClicked);
}

ExportPage::~ExportPage() {
    delete ui;
}

void ExportPage::initializePage() {
    // Load defaults if needed
}

void ExportPage::onExportClicked() {
    // Export functionality would go here
}

bool ExportPage::validatePage() {
    return true;  // Always allow to proceed
}

} // namespace NI
