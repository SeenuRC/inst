#ifndef CONNECTIONPAGE_H
#define CONNECTIONPAGE_H

#include <QWizardPage>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTextEdit>

#include <QLabel>
#include <QTextEdit>

QT_BEGIN_NAMESPACE
namespace Ui { class ConnectionPage; }
QT_END_NAMESPACE

namespace NI {

class ConnectionPage : public QWizardPage {
    Q_OBJECT

public:
    explicit ConnectionPage(QWidget* parent = nullptr);
    ~ConnectionPage() override;

    void initializePage() override;
    bool validatePage() override;
    int nextId() const override { return 1; }

private slots:
    void onConnectClicked();
    void onDisconnectClicked();
    void onInstrumentTypeChanged(int index);

private:
    void updateConnectionStatus();

    Ui::ConnectionPage *ui;

    enum class InstrumentType { SpectrumAnalyzer, NetworkAnalyzer };
    InstrumentType m_selectedType = InstrumentType::SpectrumAnalyzer;
    bool m_isConnected = false;
};

} // namespace NI

#endif // CONNECTIONPAGE_H
