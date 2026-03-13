#ifndef AMPLITUDECONFIGPAGE_H
#define AMPLITUDECONFIGPAGE_H

#include <QWizardPage>
#include <QDoubleSpinBox>
#include <QGroupBox>
#include <QGridLayout>

#include <QWizardPage>
#include <QDoubleSpinBox>

QT_BEGIN_NAMESPACE
namespace Ui { class AmplitudeConfigPage; }
QT_END_NAMESPACE

namespace NI {

class AmplitudeConfigPage : public QWizardPage {
    Q_OBJECT

public:
    explicit AmplitudeConfigPage(QWidget* parent = nullptr);
    ~AmplitudeConfigPage() override;

    void initializePage() override;
    int nextId() const override { return 3; }

private:
    void setupUi();

    QDoubleSpinBox* m_refLevelSpin;
    QDoubleSpinBox* m_attenuationSpin;
    QDoubleSpinBox* m_scaleSpin;
    Ui::AmplitudeConfigPage *ui;
};

} // namespace NI

#endif
