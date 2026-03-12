#ifndef AMPLITUDECONFIGPAGE_H
#define AMPLITUDECONFIGPAGE_H

#include <QWizardPage>
#include <QDoubleSpinBox>
#include <QGroupBox>
#include <QGridLayout>

namespace NI {

class AmplitudeConfigPage : public QWizardPage {
    Q_OBJECT

public:
    explicit AmplitudeConfigPage(QWidget* parent = nullptr);

    void initializePage() override;
    int nextId() const override { return 3; }

private:
    void setupUi();

    QDoubleSpinBox* m_refLevelSpin;
    QDoubleSpinBox* m_attenuationSpin;
    QDoubleSpinBox* m_scaleSpin;
};

} // namespace NI

#endif
