#ifndef TRIGGERPAGE_H
#define TRIGGERPAGE_H

#include <QWizardPage>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QGroupBox>
#include <QGridLayout>

namespace NI {

class TriggerPage : public QWizardPage {
    Q_OBJECT

public:
    explicit TriggerPage(QWidget* parent = nullptr);

    void initializePage() override;
    int nextId() const override { return 5; }

private:
    void setupUi();

    QComboBox* m_triggerModeCombo;
    QDoubleSpinBox* m_triggerLevelSpin;
};

} // namespace NI

#endif
