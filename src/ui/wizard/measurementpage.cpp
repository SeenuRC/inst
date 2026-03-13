#include "measurementpage.h"
#include "ui_measurementpage.h"

namespace NI {

MeasurementPage::MeasurementPage(QWidget* parent)
    : QWizardPage(parent), ui(new Ui::MeasurementPage) {

    ui->setupUi(this);

    setTitle("Step 6: Measurement");
    setSubTitle("Start the sweep and view real-time results.");

    // Connect control buttons
    connect(ui->startSweepButton, &QPushButton::clicked, this, &MeasurementPage::onStartClicked);
    connect(ui->stopSweepButton, &QPushButton::clicked, this, &MeasurementPage::onStopClicked);
    connect(ui->abortSweepButton, &QPushButton::clicked, this, &MeasurementPage::onAbortClicked);

    // Initial button states
    ui->stopSweepButton->setEnabled(false);
    ui->abortSweepButton->setEnabled(false);
}

MeasurementPage::~MeasurementPage() {
    delete ui;
}

void MeasurementPage::initializePage() {
    // Reset UI state
    ui->progressBar->setValue(0);
    ui->statusLabel->setText("Ready to start measurement");
    ui->startSweepButton->setEnabled(true);
    ui->stopSweepButton->setEnabled(false);
    ui->abortSweepButton->setEnabled(false);
}

void MeasurementPage::cleanupPage() {
    // Clean up any ongoing operations
}

void MeasurementPage::onStartClicked() {
    ui->startSweepButton->setEnabled(false);
    ui->stopSweepButton->setEnabled(true);
    ui->abortSweepButton->setEnabled(true);
    ui->statusLabel->setText("Initializing...");
    ui->progressBar->setValue(0);
}

void MeasurementPage::onStopClicked() {
    ui->startSweepButton->setEnabled(true);
    ui->stopSweepButton->setEnabled(false);
    ui->abortSweepButton->setEnabled(false);
    ui->statusLabel->setText("Measurement stopped");
}

void MeasurementPage::onAbortClicked() {
    ui->startSweepButton->setEnabled(true);
    ui->stopSweepButton->setEnabled(false);
    ui->abortSweepButton->setEnabled(false);
    ui->statusLabel->setText("Measurement aborted");
}

} // namespace NI
