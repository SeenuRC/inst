#include "connectionpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMessageBox>

namespace NI {

ConnectionPage::ConnectionPage(QWidget* parent)
    : QWizardPage(parent) {

    setTitle("Step 1: Connect to Instrument");
    setSubTitle("Select instrument type and enter VISA address to connect.");

    setupUi();
}

void ConnectionPage::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);

    auto* typeGroup = new QGroupBox("Instrument Type");
    auto* typeLayout = new QGridLayout();

    typeLayout->addWidget(new QLabel("Type:"), 0, 0);
    m_instrumentTypeCombo = new QComboBox();
    m_instrumentTypeCombo->addItem("Spectrum Analyzer", static_cast<int>(InstrumentType::SpectrumAnalyzer));
    m_instrumentTypeCombo->addItem("Network Analyzer", static_cast<int>(InstrumentType::NetworkAnalyzer));
    connect(m_instrumentTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ConnectionPage::onInstrumentTypeChanged);
    typeLayout->addWidget(m_instrumentTypeCombo, 0, 1);

    typeGroup->setLayout(typeLayout);
    mainLayout->addWidget(typeGroup);

    auto* addressGroup = new QGroupBox("VISA Address");
    auto* addressLayout = new QGridLayout();

    addressLayout->addWidget(new QLabel("Resource String:"), 0, 0);
    m_visaAddressEdit = new QLineEdit();
    m_visaAddressEdit->setPlaceholderText("TCPIP0::192.168.1.100::inst0");
    m_visaAddressEdit->setText("TCPIP0::192.168.1.100::inst0");
    addressLayout->addWidget(m_visaAddressEdit, 0, 1);

    addressGroup->setLayout(addressLayout);
    mainLayout->addWidget(addressGroup);

    auto* controlGroup = new QGroupBox("Connection Control");
    auto* controlLayout = new QHBoxLayout();

    m_connectButton = new QPushButton("Connect");
    m_connectButton->setEnabled(true);
    connect(m_connectButton, &QPushButton::clicked, this, &ConnectionPage::onConnectClicked);

    m_disconnectButton = new QPushButton("Disconnect");
    m_disconnectButton->setEnabled(false);
    connect(m_disconnectButton, &QPushButton::clicked, this, &ConnectionPage::onDisconnectClicked);

    controlLayout->addWidget(m_connectButton);
    controlLayout->addWidget(m_disconnectButton);
    controlLayout->addStretch();

    controlGroup->setLayout(controlLayout);
    mainLayout->addWidget(controlGroup);

    auto* statusGroup = new QGroupBox("Instrument Status");
    auto* statusLayout = new QVBoxLayout();

    m_statusLabel = new QLabel("Status: Not Connected");
    m_statusLabel->setStyleSheet("color: red; font-weight: bold;");
    statusLayout->addWidget(m_statusLabel);

    statusLayout->addWidget(new QLabel("Instrument Identification:"));
    m_idDisplay = new QTextEdit();
    m_idDisplay->setMaximumHeight(80);
    m_idDisplay->setReadOnly(true);
    statusLayout->addWidget(m_idDisplay);

    statusGroup->setLayout(statusLayout);
    mainLayout->addWidget(statusGroup);

    mainLayout->addStretch();

    registerField("instrumentType", m_instrumentTypeCombo);
    registerField("visaAddress", m_visaAddressEdit);
}

void ConnectionPage::initializePage() {
    m_instrumentTypeCombo->setCurrentIndex(0);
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
    QString address = m_visaAddressEdit->text().trimmed();

    if (address.isEmpty()) {
        QMessageBox::warning(this, "Invalid Address", "Please enter a VISA address.");
        return;
    }

    m_statusLabel->setText("Status: Connecting...");
    m_statusLabel->setStyleSheet("color: orange; font-weight: bold;");
    qApp->processEvents();

    m_idDisplay->setText("Simulated Connection\nKeysight N9912A FieldFox\nSN: MY12345678\nFirmware: A.02.45");

    m_isConnected = true;
    updateConnectionStatus();

    m_connectButton->setEnabled(false);
    m_disconnectButton->setEnabled(true);
}

void ConnectionPage::onDisconnectClicked() {
    m_isConnected = false;
    m_idDisplay->clear();
    updateConnectionStatus();

    m_connectButton->setEnabled(true);
    m_disconnectButton->setEnabled(false);
}

void ConnectionPage::onInstrumentTypeChanged(int index) {
    m_selectedType = static_cast<InstrumentType>(
        m_instrumentTypeCombo->itemData(index).toInt()
    );
}

void ConnectionPage::updateConnectionStatus() {
    if (m_isConnected) {
        m_statusLabel->setText("Status: Connected");
        m_statusLabel->setStyleSheet("color: green; font-weight: bold;");
    } else {
        m_statusLabel->setText("Status: Not Connected");
        m_statusLabel->setStyleSheet("color: red; font-weight: bold;");
    }
}

} // namespace NI
