#include "connectionpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMessageBox>

#include "connectionpage.h"
#include "ui_connectionpage.h"
#include <QMessageBox>

namespace NI {

ConnectionPage::ConnectionPage(QWidget* parent)
    : QWizardPage(parent), ui(new Ui::ConnectionPage) {

    ui->setupUi(this);

    // Initial item population
    ui->instrumentTypeCombo->addItem("Spectrum Analyzer", static_cast<int>(InstrumentType::SpectrumAnalyzer));
    ui->instrumentTypeCombo->addItem("Network Analyzer", static_cast<int>(InstrumentType::NetworkAnalyzer));

    // Connect signals
    connect(ui->instrumentTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ConnectionPage::onInstrumentTypeChanged);
    connect(ui->connectButton, &QPushButton::clicked, this, &ConnectionPage::onConnectClicked);
    connect(ui->disconnectButton, &QPushButton::clicked, this, &ConnectionPage::onDisconnectClicked);

    registerField("instrumentType", ui->instrumentTypeCombo);
    registerField("visaAddress", ui->visaAddressEdit);
}

ConnectionPage::~ConnectionPage() {
    delete ui;
}

void ConnectionPage::initializePage() {
    ui->instrumentTypeCombo->setCurrentIndex(0);
    m_isConnected = false;
    updateConnectionStatus();
}

bool ConnectionPage::validatePage() {
    if (!m_isConnected) {
        QMessageBox::warning(this, "Not Connected",
                            "Please connect to an instrument before proceeding.");
        return false;
    }
    return true;
}

void ConnectionPage::onConnectClicked() {
    QString address = ui->visaAddressEdit->text().trimmed();

    if (address.isEmpty()) {
        QMessageBox::warning(this, "Invalid Address", "Please enter a VISA address.");
        return;
    }

    ui->statusLabel->setText("Status: Connecting...");
    ui->statusLabel->setStyleSheet("color: orange; font-weight: bold;");
    qApp->processEvents();

    ui->idDisplay->setText("Simulated Connection\nKeysight N9912A FieldFox\nSN: MY12345678\nFirmware: A.02.45");

    m_isConnected = true;
    updateConnectionStatus();

    ui->connectButton->setEnabled(false);
    ui->disconnectButton->setEnabled(true);
}

void ConnectionPage::onDisconnectClicked() {
    m_isConnected = false;
    ui->idDisplay->clear();
    updateConnectionStatus();

    ui->connectButton->setEnabled(true);
    ui->disconnectButton->setEnabled(false);
}

void ConnectionPage::onInstrumentTypeChanged(int index) {
    m_selectedType = static_cast<InstrumentType>(
        ui->instrumentTypeCombo->itemData(index).toInt()
    );
}

void ConnectionPage::updateConnectionStatus() {
    if (m_isConnected) {
        ui->statusLabel->setText("Status: Connected");
        ui->statusLabel->setStyleSheet("color: green; font-weight: bold;");
    } else {
        ui->statusLabel->setText("Status: Not Connected");
        ui->statusLabel->setStyleSheet("color: red; font-weight: bold;");
    }
}

} // namespace NI
