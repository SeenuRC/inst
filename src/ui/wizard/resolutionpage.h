#ifndef RESOLUTIONPAGE_H
#define RESOLUTIONPAGE_H

#include <QWizardPage>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QGroupBox>
#include <QGridLayout>

namespace NI {

class ResolutionPage : public QWizardPage {
    Q_OBJECT

public:
    explicit ResolutionPage(QWidget* parent = nullptr);

    void initializePage() override;
    int nextId() const override { return 4; }

private:
    void setupUi();

    QDoubleSpinBox* m_rbwSpin;
    QDoubleSpinBox* m_vbwSpin;
    QComboBox* m_detectorCombo;
};

} // namespace NI

#endif
