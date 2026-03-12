#ifndef CONNECTIONPAGE_H
#define CONNECTIONPAGE_H

#include <QWizardPage>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTextEdit>

namespace NI {

class ConnectionPage : public QWizardPage {
    Q_OBJECT

public:
    explicit ConnectionPage(QWidget* parent = nullptr);

    void initializePage() override;
    bool validatePage() override;
    int nextId() const override { return 1; }

private slots:
    void onConnectClicked();
    void onDisconnectClicked();
    void onInstrumentTypeChanged(int index);

private:
    void setupUi();
    void updateConnectionStatus();

    QComboBox* m_instrumentTypeCombo;
    QLineEdit* m_visaAddressEdit;
    QPushButton* m_connectButton;
    QPushButton* m_disconnectButton;
    QLabel* m_statusLabel;
    QTextEdit* m_idDisplay;

    enum class InstrumentType { SpectrumAnalyzer, NetworkAnalyzer };
    InstrumentType m_selectedType = InstrumentType::SpectrumAnalyzer;
    bool m_isConnected = false;
};

} // namespace NI

#endif // CONNECTIONPAGE_H
